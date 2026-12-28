#pragma once

#include <QObject>
#include <QHash>
#include <QHostAddress>
#include <QJsonObject>
#include <QTcpServer>
#ifdef KANTOS_WEBSOCKETS
#include <QWebSocketServer>
#include <QWebSocket>
#endif
#include "LanPairingAuthority.h"
class QJsonObject;
class QTcpSocket;

// Explicitly started, one-request-per-connection HTTP transport.
// Plain HTTP has no confidentiality; production LAN enablement remains off by default.
class LanRemoteServer final : public QObject {
    Q_OBJECT
public:
    explicit LanRemoteServer(LanPairingAuthority &authority, QObject *parent = nullptr);
    bool start(const QHostAddress &localAddress, quint16 port = 0);
    void stop();
    bool listening() const { return m_server.isListening(); }
    quint16 port() const { return m_server.serverPort(); }
    quint16 webSocketPort() const;
    QString error() const { return m_error; }
    void broadcastState(const QJsonObject &state);
signals:
    void pairingRequested(const QString &requestId, const QString &deviceName);
    void commandReceived(const QString &command);
    void devicesChanged();
private:
    LanPairingAuthority &m_authority;
    QTcpServer m_server;
    QHash<QTcpSocket *, QByteArray> m_buffers;
#ifdef KANTOS_WEBSOCKETS
    QWebSocketServer m_webServer{QStringLiteral("KantOS remote"), QWebSocketServer::NonSecureMode};
    QHash<QWebSocket *, QString> m_webSessions;
    void acceptWebSockets();
#endif
    QHostAddress m_address;
    QString m_error;
    QJsonObject m_state;
    void acceptConnections();
    void readRequest(QTcpSocket *socket);
    void respond(QTcpSocket *socket, int code, const QJsonObject &body, const QByteArray &cookie = {});
    void respondAsset(QTcpSocket *socket, const QByteArray &path);
    static bool privateIpv4(const QHostAddress &address);
};
