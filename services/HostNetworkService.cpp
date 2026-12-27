#include "HostNetworkService.h"

#include <QFileInfo>
#include <QHostAddress>
#include <QNetworkInterface>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QTimer>
#include <QUrl>
#include <QVariantMap>
#if QT_VERSION >= QT_VERSION_CHECK(6, 4, 0)
#include <QNetworkInformation>
#endif

HostNetworkService::HostNetworkService(QObject *parent) : QObject(parent) {
    refresh();
#if QT_VERSION >= QT_VERSION_CHECK(6, 4, 0)
    if (QNetworkInformation::loadDefaultBackend()) {
        if (auto *information = QNetworkInformation::instance())
            connect(information, &QNetworkInformation::reachabilityChanged, this, [this] { refresh(); });
    }
#endif
}

void HostNetworkService::refresh() {
    QStringList addresses, ipv4Addresses, ipv6Addresses;
    QVariantList interfaces;
    QStringList activeNames, primaryNames;
    bool wifiKnown = false, wifiActive = false;
    for (const QNetworkInterface &device : QNetworkInterface::allInterfaces()) {
        if (device.flags().testFlag(QNetworkInterface::IsLoopBack)) continue;
        const bool active = device.flags().testFlag(QNetworkInterface::IsUp) &&
                            device.flags().testFlag(QNetworkInterface::IsRunning);
        QStringList deviceAddresses;
        for (const QNetworkAddressEntry &entry : device.addressEntries()) {
            if (entry.ip().isNull() || entry.ip().isLoopback()) continue;
            const QString address = entry.ip().toString();
            deviceAddresses << address;
            if (active) {
                addresses << address;
                if (entry.ip().protocol() == QAbstractSocket::IPv4Protocol) ipv4Addresses << address;
                else if (entry.ip().protocol() == QAbstractSocket::IPv6Protocol) {
                    if (address.startsWith(QStringLiteral("fe80:"), Qt::CaseInsensitive)) ipv6Addresses << address;
                    else ipv6Addresses.prepend(address);
                }
            }
        }
        if (active && !deviceAddresses.isEmpty()) {
            activeNames << device.humanReadableName();
            const QString name = device.name();
            if (!name.startsWith(QStringLiteral("awdl")) && !name.startsWith(QStringLiteral("llw")) &&
                !name.startsWith(QStringLiteral("utun")) && !name.startsWith(QStringLiteral("veth")))
                primaryNames << device.humanReadableName();
        }
        bool wireless = false;
#ifdef Q_OS_LINUX
        wireless = QFileInfo::exists(QStringLiteral("/sys/class/net/") + device.name() + QStringLiteral("/wireless"));
        wifiKnown |= wireless;
        wifiActive |= wireless && active;
#endif
        interfaces << QVariantMap{{QStringLiteral("name"), device.humanReadableName()},
                                  {QStringLiteral("id"), device.name()},
                                  {QStringLiteral("active"), active},
                                  {QStringLiteral("addresses"), deviceAddresses},
                                  {QStringLiteral("wirelessVerified"), wireless}};
    }
    const bool connected = !activeNames.isEmpty();
    const QStringList shown = primaryNames.isEmpty() ? activeNames : primaryNames;
    const QString status = connected ? QStringLiteral("Local link active · ") + shown.first() +
        (shown.size() > 1 ? QStringLiteral(" (+%1)").arg(shown.size() - 1) : QString())
                                     : QStringLiteral("No active non-loopback link");
    const QString wifiState = wifiKnown ? (wifiActive ? QStringLiteral("Connected · Linux wireless interface")
                                                  : QStringLiteral("Wireless interface inactive"))
                                         : QStringLiteral("Wi-Fi hardware not classified");
    if (m_connected == connected && m_status == status && m_wifiState == wifiState &&
        m_addresses == addresses && m_ipv4Addresses == ipv4Addresses && m_ipv6Addresses == ipv6Addresses && m_interfaces == interfaces) return;
    m_connected = connected; m_status = status; m_wifiState = wifiState;
    m_addresses = addresses; m_ipv4Addresses = ipv4Addresses; m_ipv6Addresses = ipv6Addresses; m_interfaces = interfaces;
    m_internetStatus = connected ? QStringLiteral("Not checked · local link only") : QStringLiteral("Offline · no local link");
    emit changed();
}

void HostNetworkService::checkInternetConnectivity() {
    refresh();
    if (!m_connected || m_probe) return;
    if (!m_manager) m_manager.reset(new QNetworkAccessManager(this));
    QNetworkRequest request(QUrl(QStringLiteral("https://example.com/")));
    m_internetStatus = QStringLiteral("Checking HTTPS…"); emit changed();
    QNetworkReply *reply = m_manager->head(request);
    m_probe = reply;
    QTimer::singleShot(5000, reply, [reply] { if (reply->isRunning()) reply->abort(); });
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        const int code = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const bool reachable = reply->error() == QNetworkReply::NoError && code >= 200 && code < 400;
        m_internetStatus = reachable ? QStringLiteral("HTTPS reachable · example.com") :
            QStringLiteral("HTTPS unavailable · ") + reply->errorString().left(80);
        m_probe = nullptr; reply->deleteLater(); emit changed();
    });
}
