#include "LanRemoteServer.h"
#include "HttpRequestParser.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QTcpSocket>
#include <QTimer>

namespace {
QByteArray deviceCookie(const QByteArray &credential) {
    return "kantos_device=" + credential + "; Path=/; HttpOnly; SameSite=Strict; Max-Age=7776000";
}
QByteArray clearDeviceCookie() {
    return "kantos_device=; Path=/; HttpOnly; SameSite=Strict; Max-Age=0";
}
QByteArray readDeviceCookie(const QByteArray &header) {
    QByteArray result;
    bool found = false;
    for (QByteArray part : header.split(';')) {
        part = part.trimmed();
        if (!part.startsWith("kantos_device=")) continue;
        if (found) return {};
        found = true;
        result = part.mid(sizeof("kantos_device=") - 1);
    }
    if (result.size() != 43) return {};
    for (char c : result)
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
              (c >= '0' && c <= '9') || c == '-' || c == '_')) return {};
    return result;
}
}
#ifdef KANTOS_WEBSOCKETS
#include <QWebSocketCorsAuthenticator>
#endif

LanRemoteServer::LanRemoteServer(LanPairingAuthority &authority, QObject *parent)
    : QObject(parent), m_authority(authority) {
    Q_INIT_RESOURCE(phone);
    connect(&m_server, &QTcpServer::newConnection, this, &LanRemoteServer::acceptConnections);
#ifdef KANTOS_WEBSOCKETS
    connect(&m_webServer, &QWebSocketServer::newConnection, this, &LanRemoteServer::acceptWebSockets);
    connect(&m_webServer, &QWebSocketServer::originAuthenticationRequired, this,
            [this](QWebSocketCorsAuthenticator *auth) {
        const QString expected = QStringLiteral("http://%1:%2").arg(m_address.toString()).arg(port());
        auth->setAllowed(auth->origin() == expected);
    });
#endif
}

quint16 LanRemoteServer::webSocketPort() const {
#ifdef KANTOS_WEBSOCKETS
    return m_webServer.serverPort();
#else
    return 0;
#endif
}

bool LanRemoteServer::privateIpv4(const QHostAddress &address) {
    bool ok = false; const quint32 ip = address.toIPv4Address(&ok);
    if (!ok) return false;
    return (ip >> 24) == 10 || (ip >> 20) == 0xAC1 || (ip >> 16) == 0xC0A8 ||
           (ip >> 16) == 0xA9FE || (ip >> 24) == 127;
}

bool LanRemoteServer::start(const QHostAddress &localAddress, quint16 port) {
    stop();
    if (!privateIpv4(localAddress)) { m_error = QStringLiteral("A specific private IPv4 interface is required"); return false; }
    if (!m_server.listen(localAddress, port)) { m_error = m_server.errorString(); return false; }
    m_address = localAddress;
#ifdef KANTOS_WEBSOCKETS
    if (!m_webServer.listen(localAddress, 0)) {
        m_error = m_webServer.errorString(); m_server.close(); return false;
    }
#endif
    m_error.clear(); return true;
}

void LanRemoteServer::stop() {
    m_server.close();
#ifdef KANTOS_WEBSOCKETS
    m_webServer.close();
    for (QWebSocket *socket : m_webSessions.keys()) socket->close();
    m_webSessions.clear();
#endif
    for (QTcpSocket *socket : m_buffers.keys()) socket->disconnectFromHost();
    m_buffers.clear();
    m_authority.clear();
}

#ifdef KANTOS_WEBSOCKETS
void LanRemoteServer::acceptWebSockets() {
    while (m_webServer.hasPendingConnections()) {
        QWebSocket *socket = m_webServer.nextPendingConnection();
        int authenticated = 0, pending = 0;
        for (const QString &session : m_webSessions) { if (session.isEmpty()) ++pending; else ++authenticated; }
        if (pending >= 2 || authenticated >= 4 || socket->requestUrl().host() != m_address.toString() ||
            socket->requestUrl().port() != webSocketPort()) { socket->close(); socket->deleteLater(); continue; }
        socket->setMaxAllowedIncomingMessageSize(512);
        m_webSessions.insert(socket, {});
        connect(socket, &QWebSocket::disconnected, this, [this, socket] { m_webSessions.remove(socket); socket->deleteLater(); });
        QTimer::singleShot(2500, socket, [this, socket] {
            if (m_webSessions.contains(socket) && m_webSessions.value(socket).isEmpty()) socket->close();
        });
        connect(socket, &QWebSocket::textMessageReceived, this, [this, socket](const QString &message) {
            if (!m_webSessions.contains(socket) || message.toUtf8().size() > 512) { socket->close(); return; }
            QJsonParseError error{};
            const QJsonDocument document = QJsonDocument::fromJson(message.toUtf8(), &error);
            if (error.error != QJsonParseError::NoError || !document.isObject()) { socket->close(); return; }
            const QJsonObject body = document.object();
            if (m_webSessions.value(socket).isEmpty()) {
                if (body.value(QStringLiteral("type")) != QStringLiteral("auth")) { socket->close(); return; }
                const QString session = body.value(QStringLiteral("session")).toString();
                if (!m_authority.validSession(session)) {
                    socket->sendTextMessage(QStringLiteral("{\"type\":\"authFailed\"}"));
                    socket->close(); return;
                }
                int authenticated = 0;
                for (const QString &existing : m_webSessions) if (!existing.isEmpty()) ++authenticated;
                if (authenticated >= 4) { socket->close(); return; }
                m_webSessions[socket] = session;
                socket->sendTextMessage(QStringLiteral("{\"type\":\"ready\"}"));
                if (!m_state.isEmpty()) socket->sendTextMessage(QString::fromUtf8(QJsonDocument(m_state).toJson(QJsonDocument::Compact)));
                return;
            }
            if (!m_authority.validSession(m_webSessions.value(socket))) { socket->close(); return; }
            if (body.value(QStringLiteral("type")) == QStringLiteral("command")) {
                const QString command = body.value(QStringLiteral("command")).toString();
                if (!m_authority.authorize(m_webSessions.value(socket), command)) { socket->close(); return; }
                emit commandReceived(command);
            } else if (body.value(QStringLiteral("type")) == QStringLiteral("ping")) {
                socket->sendTextMessage(QStringLiteral("{\"type\":\"pong\"}"));
            } else socket->close();
        });
    }
}
#endif

void LanRemoteServer::broadcastState(const QJsonObject &state) {
    m_state = state;
#ifdef KANTOS_WEBSOCKETS
    const QString payload = QString::fromUtf8(QJsonDocument(state).toJson(QJsonDocument::Compact));
    if (payload.toUtf8().size() > 2048) return;
    for (QWebSocket *socket : m_webSessions.keys()) {
        if (!m_authority.validSession(m_webSessions.value(socket))) { socket->close(); continue; }
        socket->sendTextMessage(payload);
    }
#else
    Q_UNUSED(state)
#endif
}

void LanRemoteServer::acceptConnections() {
    while (m_server.hasPendingConnections()) {
        QTcpSocket *socket = m_server.nextPendingConnection();
        int samePeer = 0;
        for (QTcpSocket *existing : m_buffers.keys()) if (existing->peerAddress() == socket->peerAddress()) ++samePeer;
        if (m_buffers.size() >= 12 || samePeer >= 2) { socket->disconnectFromHost(); socket->deleteLater(); continue; }
        m_buffers.insert(socket, {});
        connect(socket, &QTcpSocket::readyRead, this, [this, socket] { readRequest(socket); });
        connect(socket, &QTcpSocket::disconnected, this, [this, socket] { m_buffers.remove(socket); socket->deleteLater(); });
        QTimer::singleShot(3000, socket, [socket] { if (socket->state() != QAbstractSocket::UnconnectedState) socket->disconnectFromHost(); });
    }
}

void LanRemoteServer::respond(QTcpSocket *socket, int code, const QJsonObject &body, const QByteArray &cookie) {
    const QByteArray payload = QJsonDocument(body).toJson(QJsonDocument::Compact);
    const QByteArray reason = code == 200 ? "OK" : code == 400 ? "Bad Request" : code == 403 ? "Forbidden" :
                              code == 413 ? "Payload Too Large" : code == 429 ? "Too Many Requests" : "Not Found";
    QByteArray response = "HTTP/1.1 " + QByteArray::number(code) + ' ' + reason + "\r\n"
        "Content-Type: application/json\r\nCache-Control: no-store\r\nConnection: close\r\n"
        "X-Content-Type-Options: nosniff\r\nReferrer-Policy: no-referrer\r\n"
        "Content-Security-Policy: default-src 'none'\r\n" +
        (cookie.isEmpty() ? QByteArray() : "Set-Cookie: " + cookie + "\r\n") +
        "Content-Length: " + QByteArray::number(payload.size()) + "\r\n\r\n" + payload;
    socket->write(response);
    socket->disconnectFromHost();
}

void LanRemoteServer::respondAsset(QTcpSocket *socket, const QByteArray &path) {
    const QString resource = path == "/manifest.webmanifest" ? QStringLiteral(":/phone/manifest.webmanifest") :
        path == "/icon-180.png" ? QStringLiteral(":/phone/icon-180.png") :
        path == "/icon-192.png" ? QStringLiteral(":/phone/icon-192.png") :
        path == "/icon-512.png" ? QStringLiteral(":/phone/icon-512.png") :
        path == "/" ? QStringLiteral(":/phone/remote.html") :
        path == "/remote.css" ? QStringLiteral(":/phone/remote.css") :
        path == "/remote.js" ? QStringLiteral(":/phone/remote.js") :
        path == "/gesture.js" ? QStringLiteral(":/phone/gesture.js") :
        path == "/favicon.svg" ? QStringLiteral(":/phone/favicon.svg") : QString();
    QFile file(resource);
    if (resource.isEmpty() || !file.open(QIODevice::ReadOnly)) {
        respond(socket, 404, {{QStringLiteral("error"), QStringLiteral("Not found")}}); return;
    }
    const QByteArray payload = file.readAll();
    const QByteArray type = path == "/manifest.webmanifest" ? "application/manifest+json" :
        path.endsWith(".png") ? "image/png" : path == "/" ? "text/html; charset=utf-8" :
        path == "/remote.css" ? "text/css; charset=utf-8" :
        (path == "/remote.js" || path == "/gesture.js") ? "text/javascript; charset=utf-8" : "image/svg+xml";
    const QByteArray wsOrigin = "ws://" + m_address.toString().toUtf8() + ':' + QByteArray::number(webSocketPort());
    const QByteArray response = "HTTP/1.1 200 OK\r\nContent-Type: " + type +
        "\r\nCache-Control: no-store\r\nConnection: close\r\nX-Content-Type-Options: nosniff\r\n"
        "Referrer-Policy: no-referrer\r\nContent-Security-Policy: default-src 'none'; script-src 'self'; style-src 'self'; img-src 'self'; manifest-src 'self'; connect-src 'self' " + wsOrigin +
        "; base-uri 'none'; form-action 'none'\r\nContent-Length: " + QByteArray::number(payload.size()) + "\r\n\r\n" + payload;
    socket->write(response); socket->disconnectFromHost();
}

void LanRemoteServer::readRequest(QTcpSocket *socket) {
    if (!m_buffers.contains(socket)) return;
    QByteArray &buffer = m_buffers[socket];
    buffer += socket->readAll();
    const HttpRequestParse request = parseHttpRequest(buffer);
    if (request.state == HttpRequestParse::Incomplete) return;
    if (request.state != HttpRequestParse::Complete) {
        respond(socket, request.state == HttpRequestParse::TooLarge ? 413 : 400,
                {{QStringLiteral("error"), QString::fromLatin1(request.error)}});
        return;
    }
    const auto &headers = request.headers;
    const QByteArray expectedHost = m_address.toString().toUtf8() + ':' + QByteArray::number(port());
    const QByteArray origin = headers.value("origin");
    if (headers.value("host") != expectedHost || (!origin.isEmpty() && origin != "http://" + expectedHost) ||
        (request.method == "POST" && origin.isEmpty())) {
        respond(socket, 403, {{QStringLiteral("error"), QStringLiteral("Host or origin rejected")}}); return;
    }
    if (request.method == "GET") {
        if (request.target == "/config") respond(socket, 200, {{QStringLiteral("webSocketPort"), int(webSocketPort())}});
        else if (request.target == "/favicon.ico") {
            socket->write("HTTP/1.1 204 No Content\r\nContent-Length: 0\r\nCache-Control: no-store\r\nConnection: close\r\n\r\n");
            socket->disconnectFromHost();
        }
        else respondAsset(socket, request.target);
        return;
    }
    const QByteArray contentType = headers.value("content-type").toLower();
    if (contentType != "application/json" && !contentType.startsWith("application/json;")) {
        respond(socket, 400, {{QStringLiteral("error"), QStringLiteral("JSON required")}}); return;
    }
    QJsonParseError parseError{};
    const QJsonDocument document = QJsonDocument::fromJson(request.body, &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        respond(socket, 400, {{QStringLiteral("error"), QStringLiteral("Invalid JSON")}}); return;
    }
    const QJsonObject body = document.object();
    const QByteArray route = request.target;
    if (route == "/pair") {
        const QString device = body.value(QStringLiteral("deviceName")).toString();
        const QString id = m_authority.requestApproval(body.value(QStringLiteral("token")).toString(), device, body.value(QStringLiteral("category")).toString());
        if (id.isEmpty()) respond(socket, 403, {{QStringLiteral("error"), QStringLiteral("Pairing denied")}});
        else { emit pairingRequested(id, device.trimmed()); respond(socket, 200, {{QStringLiteral("requestId"), id}}); }
    } else if (route == "/pair/status") {
        const QString id = body.value(QStringLiteral("requestId")).toString();
        const auto approved = m_authority.takeApproved(id);
        if (!approved.session.isEmpty()) {
            emit devicesChanged();
            respond(socket, 200, {{QStringLiteral("state"), QStringLiteral("approved")}, {QStringLiteral("session"), approved.session},
                                  {QStringLiteral("device"), QJsonObject::fromVariantMap(m_authority.deviceForSession(approved.session))}},
                    deviceCookie(approved.deviceCredential.toLatin1()));
        }
        else respond(socket, 200, {{QStringLiteral("state"), m_authority.wasDeclined(id) ? QStringLiteral("declined") : id == m_authority.pendingId() && !id.isEmpty() ? QStringLiteral("pending") : QStringLiteral("expired")}});
    } else if (route == "/device/reauth") {
        const QString session = m_authority.authenticateDevice(QString::fromLatin1(readDeviceCookie(headers.value("cookie"))));
        if (session.isEmpty()) respond(socket, 403, {{QStringLiteral("error"), QStringLiteral("Device authorization expired or revoked")}}, clearDeviceCookie());
        else { emit devicesChanged(); respond(socket, 200, {{QStringLiteral("session"), session},
            {QStringLiteral("device"), QJsonObject::fromVariantMap(m_authority.deviceForSession(session))}}); }
    } else if (route == "/device/forget") {
        if (!m_authority.forgetCredential(QString::fromLatin1(readDeviceCookie(headers.value("cookie")))))
            respond(socket, 403, {{QStringLiteral("error"), QStringLiteral("Device authorization unavailable")}}, clearDeviceCookie());
        else { emit devicesChanged(); respond(socket, 200, {{QStringLiteral("forgotten"), true}}, clearDeviceCookie()); }
    } else if (route == "/command" || route == "/revoke" || route == "/device/rename") {
        const QByteArray bearer = headers.value("authorization");
        if (!bearer.startsWith("Bearer ") || bearer.size() > 80) {
            respond(socket, 403, {{QStringLiteral("error"), QStringLiteral("Unauthorized")}}); return;
        }
        const QString session = QString::fromLatin1(bearer.mid(7));
        if (route == "/device/rename") {
            if (!m_authority.renameDevice(session, body.value(QStringLiteral("name")).toString()))
                respond(socket, 400, {{QStringLiteral("error"), QStringLiteral("Invalid device name")}});
            else { emit devicesChanged(); respond(socket, 200, {{QStringLiteral("renamed"), true}}); }
        } else if (route == "/revoke") {
            if (!m_authority.revoke(session)) respond(socket, 403, {{QStringLiteral("error"), QStringLiteral("Unauthorized")}});
            else { emit devicesChanged(); respond(socket, 200, {{QStringLiteral("revoked"), true}}); }
        } else {
            const QString command = body.value(QStringLiteral("command")).toString();
            if (!m_authority.authorize(session, command)) respond(socket, 403, {{QStringLiteral("error"), QStringLiteral("Command rejected")}});
            else { emit commandReceived(command); respond(socket, 200, {{QStringLiteral("accepted"), true}}); }
        }
    } else respond(socket, 404, {{QStringLiteral("error"), QStringLiteral("Route unavailable")}});
}
