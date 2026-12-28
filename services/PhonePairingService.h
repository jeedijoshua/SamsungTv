#pragma once
#include <QObject>
#include <QTimer>
#include "LanPairingAuthority.h"
#include "LanRemoteServer.h"
class HostNetworkService;
class RemoteInput;
class LocalMediaService;
class Backend;

// HTTP/WS preview is available only with an explicit trusted-LAN development flag.
class PhonePairingService final : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString pendingCategory READ pendingCategory NOTIFY changed)
    Q_PROPERTY(bool awaitingApproval READ awaitingApproval NOTIFY changed)
    Q_PROPERTY(int rememberedCount READ rememberedCount NOTIFY changed)
    Q_PROPERTY(bool available READ available NOTIFY changed)
    Q_PROPERTY(bool enabled READ enabled NOTIFY changed)
    Q_PROPERTY(QString status READ status NOTIFY changed)
    Q_PROPERTY(QString connectedDevice READ connectedDevice NOTIFY changed)
    Q_PROPERTY(QString pendingDevice READ pendingDevice NOTIFY changed)
    Q_PROPERTY(QString error READ error NOTIFY changed)
    Q_PROPERTY(QString pairingUrl READ pairingUrl NOTIFY changed)
    Q_PROPERTY(QString qrImage READ qrImage NOTIFY changed)
    Q_PROPERTY(QString localAddress READ localAddress NOTIFY changed)
    Q_PROPERTY(int expiresInSeconds READ expiresInSeconds NOTIFY changed)
    Q_PROPERTY(int activeSessions READ activeSessions NOTIFY changed)
    Q_PROPERTY(QVariantList devices READ devices NOTIFY changed)
public:
    PhonePairingService(bool trustedLanDevelopment, HostNetworkService *network, RemoteInput *input,
                        LocalMediaService *media, Backend *backend, QObject *parent = nullptr);
    QString pendingCategory() const { return m_authority.pendingCategory(); }
    bool awaitingApproval() const { return m_authority.awaitingApproval(); }
    int rememberedCount() const { return m_authority.rememberedCount(); }
    bool available() const { return m_trustedLanDevelopment; }
    bool enabled() const { return m_server.listening(); }
    QString status() const;
    QString connectedDevice() const;
    QString pendingDevice() const { return m_authority.pendingDevice(); }
    QString error() const { return m_error; }
    QString pairingUrl() const;
    QString qrImage() const { return m_qrImage; }
    QString localAddress() const { return m_address; }
    int expiresInSeconds() const;
    int activeSessions() const { return m_authority.activeSessions(); }
    QVariantList devices() { return m_authority.devices(); }
    Q_INVOKABLE bool enable();
    Q_INVOKABLE void disable();
    Q_INVOKABLE bool beginPairing();
    Q_INVOKABLE bool approvePending(bool accepted);
    Q_INVOKABLE bool revokeDevice(const QString &id);
    Q_INVOKABLE void disconnectAll();
signals:
    void changed();
private:
    friend class PairingModalProbe; // Defined only in the regression executable.
    bool m_trustedLanDevelopment;
    HostNetworkService *m_network;
    RemoteInput *m_input;
    LocalMediaService *m_media;
    Backend *m_backend;
    LanPairingAuthority m_authority;
    LanRemoteServer m_server;
    QTimer m_expiryTimer;
    QTimer m_stateTimer;
    QString m_token, m_address, m_error, m_qrImage;
    void publishState();
};
