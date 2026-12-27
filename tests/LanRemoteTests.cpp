#include <QtTest>
#include <QEventLoop>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTcpSocket>
#include <QTimer>
#include "services/LanRemoteServer.h"

class LanRemoteTests : public QObject {
    Q_OBJECT
private slots:
    void authenticatedTransport();
};

static QByteArray post(quint16 port, const QByteArray &route, const QJsonObject &body,
                       const QByteArray &origin = {}, const QByteArray &bearer = {}) {
    QTcpSocket socket;
    socket.connectToHost(QHostAddress::LocalHost, port);
    if (!socket.waitForConnected(1000)) return {};
    const QByteArray payload = QJsonDocument(body).toJson(QJsonDocument::Compact);
    const QByteArray host = "127.0.0.1:" + QByteArray::number(port);
    QByteArray request = "POST " + route + " HTTP/1.1\r\nHost: " + host +
        "\r\nContent-Type: application/json\r\nContent-Length: " + QByteArray::number(payload.size()) + "\r\n";
    if (!origin.isEmpty()) request += "Origin: " + origin + "\r\n";
    if (!bearer.isEmpty()) request += "Authorization: Bearer " + bearer + "\r\n";
    socket.write(request + "\r\n" + payload);
    socket.flush();
    QEventLoop loop;
    QObject::connect(&socket, &QTcpSocket::readyRead, &loop, &QEventLoop::quit);
    QTimer::singleShot(1500, &loop, &QEventLoop::quit);
    loop.exec();
    return socket.readAll();
}

static QJsonObject responseBody(const QByteArray &response) {
    return QJsonDocument::fromJson(response.mid(response.indexOf("\r\n\r\n") + 4)).object();
}

void LanRemoteTests::authenticatedTransport() {
    qint64 now = 1000;
    LanPairingAuthority authority([&now] { return now; });
    LanRemoteServer server(authority);
    QVERIFY(!server.listening());
    QVERIFY(!server.start(QHostAddress::AnyIPv4));
    if (!server.start(QHostAddress::LocalHost))
        QSKIP(qPrintable(QStringLiteral("Local TCP listener unavailable in this environment: ") + server.error()), "");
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
    const QByteArray accepted = post(server.port(), "/command", {{QStringLiteral("command"), QStringLiteral("home")}}, {}, session.toLatin1());
    QVERIFY(accepted.startsWith("HTTP/1.1 200"));
    QCOMPARE(commands.size(), 1);
    const QByteArray forbidden = post(server.port(), "/command", {{QStringLiteral("command"), QStringLiteral("shell")}}, {}, session.toLatin1());
    QVERIFY(forbidden.startsWith("HTTP/1.1 403"));
    const QByteArray revoked = post(server.port(), "/revoke", {}, {}, session.toLatin1());
    QVERIFY(revoked.startsWith("HTTP/1.1 200"));
    const QByteArray afterRevocation = post(server.port(), "/command", {{QStringLiteral("command"), QStringLiteral("home")}}, {}, session.toLatin1());
    QVERIFY(afterRevocation.startsWith("HTTP/1.1 403"));
    server.stop();
    QVERIFY(!server.listening());
}

QTEST_GUILESS_MAIN(LanRemoteTests)
#include "LanRemoteTests.moc"
