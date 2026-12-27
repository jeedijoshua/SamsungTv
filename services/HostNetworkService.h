#pragma once

#include <QObject>
#include <QPointer>
#include <QNetworkAccessManager>
#include <QVariantList>
#include <memory>
#include "ServiceInterfaces.h"

// Link/interface snapshot. Connectivity to the Internet is intentionally not inferred.
class HostNetworkService final : public QObject, public INetworkService {
    Q_OBJECT
    Q_PROPERTY(bool connected READ connected NOTIFY changed)
    Q_PROPERTY(QString statusText READ status NOTIFY changed)
    Q_PROPERTY(QStringList addresses READ addresses NOTIFY changed)
    Q_PROPERTY(QStringList ipv4Addresses READ ipv4Addresses NOTIFY changed)
    Q_PROPERTY(QStringList ipv6Addresses READ ipv6Addresses NOTIFY changed)
    Q_PROPERTY(QVariantList interfaces READ interfaces NOTIFY changed)
    Q_PROPERTY(QString wifiState READ wifiState NOTIFY changed)
    Q_PROPERTY(QString internetStatus READ internetStatus NOTIFY changed)
    Q_PROPERTY(bool controlAvailable READ canControlWifi CONSTANT)
public:
    explicit HostNetworkService(QObject *parent = nullptr);
    QString status() const override { return m_status; }
    bool wifiEnabled() const override { return false; } // No verified Wi-Fi adapter/control API yet.
    void setWifiEnabled(bool) override {}
    bool connected() const { return m_connected; }
    QStringList addresses() const { return m_addresses; }
    QStringList ipv4Addresses() const { return m_ipv4Addresses; }
    QStringList ipv6Addresses() const { return m_ipv6Addresses; }
    QVariantList interfaces() const { return m_interfaces; }
    QString wifiState() const { return m_wifiState; }
    QString internetStatus() const { return m_internetStatus; }
    Q_INVOKABLE void refresh();
    Q_INVOKABLE void checkInternetConnectivity();
signals:
    void changed();
private:
    bool m_connected = false;
    QString m_status, m_wifiState;
    QStringList m_addresses;
    QStringList m_ipv4Addresses, m_ipv6Addresses;
    QVariantList m_interfaces;
    QString m_internetStatus = QStringLiteral("Not checked · local link only");
    std::unique_ptr<QNetworkAccessManager> m_manager;
    QPointer<class QNetworkReply> m_probe;
};
