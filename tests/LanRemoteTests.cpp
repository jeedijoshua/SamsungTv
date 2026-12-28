#include <QtTest>
#include <QEventLoop>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTcpSocket>
#include <QTimer>
#include <QFile>
#include <QJSEngine>
#include "services/LanRemoteServer.h"
#include "services/HttpRequestParser.h"

class LanRemoteTests : public QObject {
    Q_OBJECT
private slots:
    void safariRequestParsing();
    void rejectAmbiguousFraming();
    void bundledAssetsPresent();
    void touchGestureDecisions();
    void authenticatedTransport();
};

void LanRemoteTests::bundledAssetsPresent() {
    LanPairingAuthority authority;
    LanRemoteServer server(authority); // Initializes the static resource bundle without listening.
    for (const QByteArray &name : {QByteArray("remote.html"), QByteArray("remote.css"),
                                   QByteArray("remote.js"), QByteArray("gesture.js"), QByteArray("favicon.svg")}) {
        QFile asset(QStringLiteral(":/phone/") + QString::fromLatin1(name));
        QVERIFY2(asset.open(QIODevice::ReadOnly), name.constData());
        QVERIFY(!asset.readAll().isEmpty());
    }
}

void LanRemoteTests::touchGestureDecisions() {
    LanPairingAuthority authority; LanRemoteServer server(authority);
    QFile file(QStringLiteral(":/phone/gesture.js")); QVERIFY(file.open(QIODevice::ReadOnly));
    QJSEngine engine;
    const QJSValue evaluated = engine.evaluate(QString::fromUtf8(file.readAll()));
    QVERIFY(!evaluated.isError());
    const QJSValue gesture = engine.globalObject().property(QStringLiteral("KantosGesture"));
    const QJSValue tap = engine.globalObject().property(QStringLiteral("KantosTap"));
    QVERIFY(gesture.isCallable()); QVERIFY(tap.isCallable());
    QCOMPARE(gesture.call({40, 2}).toString(), QStringLiteral("right"));
    QCOMPARE(gesture.call({-40, 2}).toString(), QStringLiteral("left"));
    QCOMPARE(gesture.call({2, 40}).toString(), QStringLiteral("down"));
    QCOMPARE(gesture.call({2, -40}).toString(), QStringLiteral("up"));
    QCOMPARE(gesture.call({8, 6}).toString(), QString());
    QCOMPARE(gesture.call({30, 28}).toString(), QString());
    QVERIFY(tap.call({2, 3, 180, false}).toBool());
    QVERIFY(!tap.call({40, 0, 180, true}).toBool());
    QVERIFY(!tap.call({2, 3, 600, false}).toBool());
    QVERIFY(!tap.call({2, 3, 180, true}).toBool());
}


void LanRemoteTests::safariRequestParsing() {
    const QByteArray request = "GET / HTTP/1.1\r\nHost: 192.168.1.7:50123\r\nUser-Agent: Mozilla/5.0 (iPhone)\r\n"
        "Accept: text/html,application/xhtml+xml\r\nAccept: application/json\r\nAccept-Language: en-US,en;q=0.9\r\n"
        "Accept-Encoding: gzip, deflate\r\nConnection: keep-alive\r\nCookie: pref=a:b\r\n"
        "Referer: http://192.168.1.7:50123/path\r\nCache-Control: no-cache\r\n"
        "Sec-Fetch-Mode: navigate\r\nX-Unknown: value:with:colons\r\n\r\n";
    for (int split = 1; split < request.size(); ++split) {
        QCOMPARE(parseHttpRequest(request.left(split)).state, HttpRequestParse::Incomplete);
        const QByteArray first = request.left(split), second = request.mid(split);
        QCOMPARE(parseHttpRequest(first + second).state, HttpRequestParse::Complete);
    }
    const HttpRequestParse parsed = parseHttpRequest(request);
    QCOMPARE(parsed.method, QByteArray("GET"));
    QCOMPARE(parsed.target, QByteArray("/"));
    QCOMPARE(parsed.headers.value("host"), QByteArray("192.168.1.7:50123"));
    QCOMPARE(parsed.headers.value("x-unknown"), QByteArray("value:with:colons"));
    const QByteArray body = "{\"token\":\"a:b\"}";
    const QByteArray postRequest = "POST /pair HTTP/1.1\r\nhOsT: 192.168.1.7:50123\r\n"
        "Origin: http://192.168.1.7:50123\r\nContent-Type: application/json\r\nContent-Length: " +
        QByteArray::number(body.size()) + "\r\n\r\n" + body;
    QCOMPARE(parseHttpRequest(postRequest.left(postRequest.size()-1)).state, HttpRequestParse::Incomplete);
    QCOMPARE(parseHttpRequest(postRequest).body, body);
}

void LanRemoteTests::rejectAmbiguousFraming() {
    const QByteArray base = "GET / HTTP/1.1\r\nHost: 127.0.0.1:1234\r\n";
    const QList<QByteArray> bad = {
        base + " Bad: fold\r\n\r\n", base + "Bad Name: x\r\n\r\n",
        base + "X-Test: x\n\r\n", base + "X-Test: x\rZ\r\n\r\n",
        base + "Host: 127.0.0.1:1234\r\n\r\n",
        base + "Transfer-Encoding: chunked\r\n\r\n",
        base + "Content-Length: 0\r\n\r\n",
        base + QByteArray("X-Nul: a") + QByteArray(1, '\0') + "b\r\n\r\n",
        base + "\r\nGET / HTTP/1.1\r\n\r\n"
    };
    for (const QByteArray &request : bad) QVERIFY(parseHttpRequest(request).state != HttpRequestParse::Complete);
    QCOMPARE(parseHttpRequest(QByteArray(2050, 'x')).state, HttpRequestParse::TooLarge);
    const QByteArray postBase = "POST /pair HTTP/1.1\r\nHost: 127.0.0.1:1234\r\nContent-Type: application/json\r\n";
    for (const QByteArray &field : {QByteArray("Content-Length: 1\r\nContent-Length: 1\r\n"),
                                    QByteArray("Content-Length: 1, 1\r\n"),
                                    QByteArray("Transfer-Encoding: chunked\r\nContent-Length: 1\r\n")})
        QVERIFY(parseHttpRequest(postBase + field + "\r\nx").state != HttpRequestParse::Complete);
}

static QByteArray post(quint16 port, const QByteArray &route, const QJsonObject &body,
                       const QByteArray &origin = {}, const QByteArray &bearer = {}, const QByteArray &cookie = {}) {
    QTcpSocket socket;
    socket.connectToHost(QHostAddress::LocalHost, port);
    if (!socket.waitForConnected(1000)) return {};
    const QByteArray payload = QJsonDocument(body).toJson(QJsonDocument::Compact);
    const QByteArray host = "127.0.0.1:" + QByteArray::number(port);
    QByteArray request = "POST " + route + " HTTP/1.1\r\nHost: " + host +
        "\r\nContent-Type: application/json\r\nContent-Length: " + QByteArray::number(payload.size()) + "\r\n";
    request += "Origin: " + (origin.isEmpty() ? "http://" + host : origin) + "\r\n";
    if (!bearer.isEmpty()) request += "Authorization: Bearer " + bearer + "\r\n";
    if (!cookie.isEmpty()) request += "Cookie: " + cookie + "\r\n";
    socket.write(request + "\r\n" + payload);
    socket.flush();
    QEventLoop loop;
    QObject::connect(&socket, &QTcpSocket::disconnected, &loop, &QEventLoop::quit);
    QTimer::singleShot(1500, &loop, &QEventLoop::quit);
    loop.exec();
    return socket.readAll();
}

static QJsonObject responseBody(const QByteArray &response) {
    return QJsonDocument::fromJson(response.mid(response.indexOf("\r\n\r\n") + 4)).object();
}

static QByteArray get(quint16 port, const QByteArray &route) {
    QTcpSocket socket;
    socket.connectToHost(QHostAddress::LocalHost, port);
    if (!socket.waitForConnected(1000)) return {};
    socket.write("GET " + route + " HTTP/1.1\r\nHost: 127.0.0.1:" + QByteArray::number(port) +
                 "\r\nUser-Agent: Mozilla/5.0 (iPhone)\r\nAccept: text/html\r\n"
                 "Accept-Language: en-US\r\nSec-Fetch-Mode: navigate\r\n\r\n");
    socket.flush();
    QEventLoop loop;
    QObject::connect(&socket, &QTcpSocket::disconnected, &loop, &QEventLoop::quit);
    QTimer::singleShot(1500, &loop, &QEventLoop::quit);
    loop.exec();
    return socket.readAll();
}

static bool correctLength(const QByteArray &response) {
    const int end = response.indexOf("\r\n\r\n");
    if (end < 0) return false;
    const QByteArray name = "Content-Length: ";
    const int start = response.indexOf(name);
    if (start < 0 || start > end) return false;
    const int lineEnd = response.indexOf("\r\n", start);
    bool ok = false;
    const int length = response.mid(start + name.size(), lineEnd - start - name.size()).toInt(&ok);
    return ok && response.size() - end - 4 == length;
}

void LanRemoteTests::authenticatedTransport() {
    qint64 now = 1000;
    LanPairingAuthority authority([&now] { return now; });
    LanRemoteServer server(authority);
    QVERIFY(!server.listening());
    QVERIFY(!server.start(QHostAddress::AnyIPv4));
    if (!server.start(QHostAddress::LocalHost))
        QSKIP(qPrintable(QStringLiteral("Local TCP listener unavailable in this environment: ") + server.error()), "");
    for (const auto &asset : {QPair<QByteArray, QByteArray>{"/", "text/html; charset=utf-8"},
                              {"/remote.css", "text/css; charset=utf-8"},
                              {"/remote.js", "text/javascript; charset=utf-8"},
                              {"/gesture.js", "text/javascript; charset=utf-8"},
                              {"/favicon.svg", "image/svg+xml"}}) {
        const QByteArray page = get(server.port(), asset.first);
        QVERIFY(page.startsWith("HTTP/1.1 200 OK\r\n"));
        QVERIFY(page.contains("Content-Type: " + asset.second + "\r\n"));
        QVERIFY(correctLength(page));
    }
    const QByteArray icon = get(server.port(), "/favicon.ico");
    QVERIFY(icon.startsWith("HTTP/1.1 204 No Content\r\n"));
    QVERIFY(correctLength(icon));
#ifdef KANTOS_WEBSOCKETS
    QVERIFY(server.webSocketPort() != 0);
    QTcpSocket unauthorizedWebSocket;
    unauthorizedWebSocket.connectToHost(QHostAddress::LocalHost, server.webSocketPort());
    QVERIFY(unauthorizedWebSocket.waitForConnected(1000));
    unauthorizedWebSocket.write("GET / HTTP/1.1\r\nHost: 127.0.0.1:" + QByteArray::number(server.webSocketPort()) +
        "\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Version: 13\r\n"
        "Sec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\nOrigin: http://evil.example\r\n\r\n");
    unauthorizedWebSocket.flush();
    QEventLoop deniedLoop;
    QObject::connect(&unauthorizedWebSocket, &QTcpSocket::readyRead, &deniedLoop, &QEventLoop::quit);
    QObject::connect(&unauthorizedWebSocket, &QTcpSocket::disconnected, &deniedLoop, &QEventLoop::quit);
    QTimer::singleShot(1500, &deniedLoop, &QEventLoop::quit);
    deniedLoop.exec();
    const QByteArray denial = unauthorizedWebSocket.readAll();
    QVERIFY2(unauthorizedWebSocket.state() == QAbstractSocket::UnconnectedState &&
             !denial.startsWith("HTTP/1.1 101"), "Invalid-Origin WebSocket was not rejected");
#endif
    QSignalSpy commands(&server, &LanRemoteServer::commandReceived);
    const QByteArray badOrigin = post(server.port(), "/pair", {{QStringLiteral("token"), QStringLiteral("x")}}, "http://evil.example");
    QVERIFY(badOrigin.startsWith("HTTP/1.1 403"));
    const QByteArray denied = post(server.port(), "/command", {{QStringLiteral("command"), QStringLiteral("home")}});
    QVERIFY(denied.startsWith("HTTP/1.1 403"));
    const QString token = authority.beginPairing();
    const QByteArray paired = post(server.port(), "/pair", {{QStringLiteral("token"), token}, {QStringLiteral("deviceName"), QStringLiteral("Phone")}});
    QVERIFY(paired.startsWith("HTTP/1.1 200"));
    const QString id = responseBody(paired).value(QStringLiteral("requestId")).toString();
    QVERIFY(!id.isEmpty());
    const QByteArray waiting = post(server.port(), "/pair/status", {{QStringLiteral("requestId"), id}});
    QCOMPARE(responseBody(waiting).value(QStringLiteral("state")).toString(), QStringLiteral("pending"));
    QVERIFY(authority.approve(id, true));
    const QByteArray approved = post(server.port(), "/pair/status", {{QStringLiteral("requestId"), id}});
    const QString session = responseBody(approved).value(QStringLiteral("session")).toString();
    QVERIFY(!session.isEmpty());
    const int cookieStart = approved.indexOf("Set-Cookie: kantos_device=");
    QVERIFY(cookieStart > 0);
    const int cookieEnd = approved.indexOf(';', cookieStart);
    const QByteArray cookie = approved.mid(cookieStart + sizeof("Set-Cookie: ") - 1,
                                           cookieEnd - cookieStart - (sizeof("Set-Cookie: ") - 1));
    QVERIFY(approved.contains("HttpOnly; SameSite=Strict"));
    QVERIFY(!cookie.isEmpty());
    const QByteArray restored = post(server.port(), "/device/reauth", {}, {}, {}, cookie);
    const QString restoredSession = responseBody(restored).value(QStringLiteral("session")).toString();
    QVERIFY(!restoredSession.isEmpty());
    QVERIFY(!post(server.port(), "/command", {{QStringLiteral("command"), QStringLiteral("home")}}, {}, session.toLatin1()).startsWith("HTTP/1.1 200"));
    const QByteArray accepted = post(server.port(), "/command", {{QStringLiteral("command"), QStringLiteral("home")}}, {}, restoredSession.toLatin1());
    QVERIFY(accepted.startsWith("HTTP/1.1 200"));
    QCOMPARE(commands.size(), 1);
    const QByteArray forbidden = post(server.port(), "/command", {{QStringLiteral("command"), QStringLiteral("shell")}}, {}, restoredSession.toLatin1());
    QVERIFY(forbidden.startsWith("HTTP/1.1 403"));
    const QByteArray revoked = post(server.port(), "/revoke", {}, {}, restoredSession.toLatin1());
    QVERIFY(revoked.startsWith("HTTP/1.1 200"));
    const QByteArray afterRevocation = post(server.port(), "/command", {{QStringLiteral("command"), QStringLiteral("home")}}, {}, restoredSession.toLatin1());
    QVERIFY(afterRevocation.startsWith("HTTP/1.1 403"));
    const QByteArray reconnected = post(server.port(), "/device/reauth", {}, {}, {}, cookie);
    QVERIFY(reconnected.startsWith("HTTP/1.1 200"));
    const QByteArray forgotten = post(server.port(), "/device/forget", {}, {}, {}, cookie);
    QVERIFY(forgotten.startsWith("HTTP/1.1 200"));
    QVERIFY(forgotten.contains("Max-Age=0"));
    QVERIFY(post(server.port(), "/device/reauth", {}, {}, {}, cookie).startsWith("HTTP/1.1 403"));
    server.stop();
    QVERIFY(!server.listening());
}

QTEST_GUILESS_MAIN(LanRemoteTests)
#include "LanRemoteTests.moc"
