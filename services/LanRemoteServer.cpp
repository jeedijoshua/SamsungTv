#include "LanRemoteServer.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QTcpSocket>
#include <QTimer>

LanRemoteServer::LanRemoteServer(LanPairingAuthority &authority, QObject *parent)
    : QObject(parent), m_authority(authority) {
    connect(&m_server, &QTcpServer::newConnection, this, &LanRemoteServer::acceptConnections);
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
    m_address = localAddress; m_error.clear(); return true;
}

void LanRemoteServer::stop() {
    m_server.close();
    for (QTcpSocket *socket : m_buffers.keys()) socket->disconnectFromHost();
    m_buffers.clear();
    m_authority.clear();
}

void LanRemoteServer::acceptConnections() {
    while (m_server.hasPendingConnections()) {
        QTcpSocket *socket = m_server.nextPendingConnection();
        if (m_buffers.size() >= 4) { socket->disconnectFromHost(); socket->deleteLater(); continue; }
        m_buffers.insert(socket, {});
        connect(socket, &QTcpSocket::readyRead, this, [this, socket] { readRequest(socket); });
        connect(socket, &QTcpSocket::disconnected, this, [this, socket] { m_buffers.remove(socket); socket->deleteLater(); });
        QTimer::singleShot(10000, socket, [socket] { if (socket->state() != QAbstractSocket::UnconnectedState) socket->disconnectFromHost(); });
    }
}

void LanRemoteServer::respond(QTcpSocket *socket, int code, const QJsonObject &body) {
    const QByteArray payload = QJsonDocument(body).toJson(QJsonDocument::Compact);
    const QByteArray reason = code == 200 ? "OK" : code == 400 ? "Bad Request" : code == 403 ? "Forbidden" :
                              code == 413 ? "Payload Too Large" : code == 429 ? "Too Many Requests" : "Not Found";
    QByteArray response = "HTTP/1.1 " + QByteArray::number(code) + ' ' + reason + "\r\n"
        "Content-Type: application/json\r\nCache-Control: no-store\r\nConnection: close\r\n"
        "X-Content-Type-Options: nosniff\r\nReferrer-Policy: no-referrer\r\n"
        "Content-Security-Policy: default-src 'none'\r\nContent-Length: " + QByteArray::number(payload.size()) + "\r\n\r\n" + payload;
    socket->write(response);
    socket->disconnectFromHost();
}

void LanRemoteServer::readRequest(QTcpSocket *socket) {
    if (!m_buffers.contains(socket)) return;
    QByteArray &buffer = m_buffers[socket];
    buffer += socket->readAll();
    if (buffer.size() > 4096) { respond(socket, 413, {{QStringLiteral("error"), QStringLiteral("Request too large")}}); return; }
    const int boundary = buffer.indexOf("\r\n\r\n");
    if (boundary < 0) return;
    if (boundary > 2048) { respond(socket, 413, {{QStringLiteral("error"), QStringLiteral("Headers too large")}}); return; }
    const QList<QByteArray> lines = buffer.left(boundary).split('\n');
    if (lines.isEmpty() || !lines.first().endsWith('\r')) { respond(socket, 400, {{QStringLiteral("error"), QStringLiteral("Invalid request")}}); return; }
    const QList<QByteArray> request = lines.first().trimmed().split(' ');
    if (request.size() != 3 || request.at(0) != "POST" || request.at(2) != "HTTP/1.1") {
        respond(socket, 400, {{QStringLiteral("error"), QStringLiteral("Unsupported method")}}); return;
    }
    QHash<QByteArray, QByteArray> headers;
    for (int i = 1; i < lines.size(); ++i) {
        if (!lines.at(i).endsWith('\r')) { respond(socket, 400, {{QStringLiteral("error"), QStringLiteral("Invalid header line")}}); return; }
        const QByteArray line = lines.at(i).trimmed(); const int colon = line.indexOf(':');
        if (colon < 1) { respond(socket, 400, {{QStringLiteral("error"), QStringLiteral("Invalid header")}}); return; }
        const QByteArray key = line.left(colon).toLower();
        if (headers.contains(key)) { respond(socket, 400, {{QStringLiteral("error"), QStringLiteral("Duplicate header")}}); return; }
        headers.insert(key, line.mid(colon + 1).trimmed());
    }
    const QByteArray expectedHost = m_address.toString().toUtf8() + ':' + QByteArray::number(port());
    const QByteArray origin = headers.value("origin");
    if (headers.value("host") != expectedHost || (!origin.isEmpty() && origin != "http://" + expectedHost) ||
        headers.contains("transfer-encoding") || !headers.value("content-type").startsWith("application/json")) {
        respond(socket, 403, {{QStringLiteral("error"), QStringLiteral("Host or origin rejected")}}); return;
    }
    bool lengthOk = false; const int length = headers.value("content-length").toInt(&lengthOk);
    if (!lengthOk || length < 0 || length > 2048) {
        respond(socket, 413, {{QStringLiteral("error"), QStringLiteral("Invalid body length")}}); return;
    }
    if (buffer.size() < boundary + 4 + length) return;
    if (buffer.size() != boundary + 4 + length) { respond(socket, 400, {{QStringLiteral("error"), QStringLiteral("Extra data")}}); return; }
    QJsonParseError parseError{};
    const QJsonDocument document = QJsonDocument::fromJson(buffer.mid(boundary + 4, length), &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        respond(socket, 400, {{QStringLiteral("error"), QStringLiteral("Invalid JSON")}}); return;
    }
    const QJsonObject body = document.object();
    const QByteArray route = request.at(1);
    if (route == "/pair") {
        const QString device = body.value(QStringLiteral("deviceName")).toString();
        const QString id = m_authority.requestApproval(body.value(QStringLiteral("token")).toString(), device);
        if (id.isEmpty()) respond(socket, 403, {{QStringLiteral("error"), QStringLiteral("Pairing denied")}});
        else { emit pairingRequested(id, device.trimmed()); respond(socket, 200, {{QStringLiteral("requestId"), id}}); }
    } else if (route == "/pair/status") {
        const QString id = body.value(QStringLiteral("requestId")).toString();
        const QString session = m_authority.takeApprovedSession(id);
        if (!session.isEmpty()) respond(socket, 200, {{QStringLiteral("state"), QStringLiteral("approved")}, {QStringLiteral("session"), session}});
        else respond(socket, 200, {{QStringLiteral("state"), id == m_authority.pendingId() && !id.isEmpty() ? QStringLiteral("pending") : QStringLiteral("expired")}});
    } else if (route == "/command" || route == "/revoke") {
        const QByteArray bearer = headers.value("authorization");
        if (!bearer.startsWith("Bearer ") || bearer.size() > 80) {
            respond(socket, 403, {{QStringLiteral("error"), QStringLiteral("Unauthorized")}}); return;
        }
        const QString session = QString::fromLatin1(bearer.mid(7));
        if (route == "/revoke") {
            if (!m_authority.revoke(session)) respond(socket, 403, {{QStringLiteral("error"), QStringLiteral("Unauthorized")}});
            else respond(socket, 200, {{QStringLiteral("revoked"), true}});
        } else {
            const QString command = body.value(QStringLiteral("command")).toString();
            if (!m_authority.authorize(session, command)) respond(socket, 403, {{QStringLiteral("error"), QStringLiteral("Command rejected")}});
            else { emit commandReceived(command); respond(socket, 200, {{QStringLiteral("accepted"), true}}); }
        }
    } else respond(socket, 404, {{QStringLiteral("error"), QStringLiteral("Route unavailable")}});
}
