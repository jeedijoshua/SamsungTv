#include "PhonePairingService.h"
#include "HostNetworkService.h"
#include "LocalMediaService.h"
#include "platform/Backend.h"
#include "platform/RemoteInput.h"
#include "PairingQr.h"
#include <QBuffer>
#include <QHostAddress>
#include <QJsonObject>
#include <QStandardPaths>

PhonePairingService::PhonePairingService(bool trustedLanDevelopment, HostNetworkService *network, RemoteInput *input,
                                       LocalMediaService *media, Backend *backend, QObject *parent)
    : QObject(parent), m_trustedLanDevelopment(trustedLanDevelopment), m_network(network), m_input(input),
      m_media(media), m_backend(backend),
      m_authority({}, QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation) + QStringLiteral("/phone-devices.json")),
      m_server(m_authority, this) {
    connect(&m_server, &LanRemoteServer::commandReceived, this, [this](const QString &command) {
        if (!m_authority.awaitingApproval()) m_input->submit(RemoteInput::Source::AuthenticatedLan, command);
    });
    connect(&m_server, &LanRemoteServer::pairingRequested, this, [this] {
        m_token.clear(); m_qrImage.clear(); emit changed();
    });
    connect(&m_server, &LanRemoteServer::devicesChanged, this, [this] { publishState(); emit changed(); });
    m_stateTimer.setSingleShot(true);
    m_stateTimer.setInterval(250);
    connect(&m_stateTimer, &QTimer::timeout, this, &PhonePairingService::publishState);
    connect(m_media, &LocalMediaService::changed, this, [this] { if (enabled() && !m_stateTimer.isActive()) m_stateTimer.start(); });
    connect(m_backend, &Backend::changed, this, [this] { if (enabled() && !m_stateTimer.isActive()) m_stateTimer.start(); });
    connect(m_network, &HostNetworkService::changed, this, [this] {
        if (enabled() && !m_network->ipv4Addresses().contains(m_address)) {
            disable(); m_error = QStringLiteral("Network address changed · enable again"); emit changed();
        }
    });
    m_expiryTimer.setInterval(1000);
    connect(&m_expiryTimer, &QTimer::timeout, this, [this] {
        m_authority.expire();
        if (expiresInSeconds() == 0) { m_expiryTimer.stop(); m_token.clear(); m_qrImage.clear(); }
        emit changed();
    });
}
QString PhonePairingService::status() const {
    if (!m_trustedLanDevelopment) return QStringLiteral("Disabled · encrypted transport required");
    return enabled() ? QStringLiteral("Trusted LAN preview · unencrypted") : QStringLiteral("Disabled");
}
QString PhonePairingService::connectedDevice() const {
    return QStringLiteral("%1 sessions · %2 of 5 remembered").arg(m_authority.activeSessions()).arg(m_authority.rememberedCount());
}
QString PhonePairingService::pairingUrl() const {
    if (!enabled() || m_token.isEmpty() || expiresInSeconds() == 0) return {};
    return QStringLiteral("http://%1:%2/#%3").arg(m_address).arg(m_server.port()).arg(m_token);
}
int PhonePairingService::expiresInSeconds() const {
    return int((m_authority.pairingExpiresInMs() + 999) / 1000);
}
bool PhonePairingService::enable() {
    if (!m_trustedLanDevelopment) { m_error = QStringLiteral("Use --trusted-lan-remote only on a trusted private LAN"); emit changed(); return false; }
    m_network->refresh();
    for (const QString &candidate : m_network->ipv4Addresses()) {
        const QHostAddress address(candidate);
        if (address.isLoopback()) continue;
        if (m_server.start(address, 46241)) {
            m_address = candidate; m_error.clear(); publishState(); emit changed(); return true;
        }
    }
    m_error = QStringLiteral("No usable private IPv4 interface or local socket permission"); emit changed(); return false;
}
void PhonePairingService::disable() {
    m_expiryTimer.stop(); m_stateTimer.stop(); m_server.stop(); m_token.clear(); m_qrImage.clear(); m_address.clear(); emit changed();
}
bool PhonePairingService::beginPairing() {
    if (!enabled()) { m_error = QStringLiteral("Enable the trusted LAN preview first"); emit changed(); return false; }
    if (m_authority.rememberedCount() >= 5) { m_error = QStringLiteral("Device limit reached · revoke an old phone first"); emit changed(); return false; }
    m_token = m_authority.beginPairing(); m_error.clear();
    const QImage qr = pairingQr(pairingUrl().toLatin1());
    if (qr.isNull()) { m_error = QStringLiteral("Pairing URL exceeds QR capacity"); m_token.clear(); emit changed(); return false; }
    QByteArray png; QBuffer buffer(&png); buffer.open(QIODevice::WriteOnly);
    if (!qr.save(&buffer, "PNG")) { m_error = QStringLiteral("QR image generation failed"); m_token.clear(); emit changed(); return false; }
    m_qrImage = QStringLiteral("data:image/png;base64,") + QString::fromLatin1(png.toBase64());
    m_expiryTimer.start(); emit changed(); return true;
}
bool PhonePairingService::approvePending(bool accepted) {
    const QString id = m_authority.pendingId();
    if (id.isEmpty() || !m_authority.approve(id, accepted)) {
        m_error = QStringLiteral("Approval failed · check device limit and settings storage"); emit changed(); return false;
    }
    m_error.clear();
    if (!accepted) m_expiryTimer.stop();
    publishState(); emit changed(); return true;
}
bool PhonePairingService::revokeDevice(const QString &id) {
    if (!m_authority.revokeDevice(id)) return false;
    publishState(); emit changed(); return true;
}
void PhonePairingService::disconnectAll() { m_authority.clear(); m_token.clear(); m_qrImage.clear(); m_expiryTimer.stop(); publishState(); emit changed(); }
void PhonePairingService::publishState() {
    if (!enabled()) return;
    m_server.broadcastState({{QStringLiteral("type"), QStringLiteral("state")},
        {QStringLiteral("media"), m_media->kind().isEmpty() ? QStringLiteral("No media") : m_media->state()},
        {QStringLiteral("playing"), m_media->playing()},
        {QStringLiteral("positionMs"), double(m_media->position())},
        {QStringLiteral("durationMs"), double(m_media->duration())},
        {QStringLiteral("seekable"), m_media->seekable()},
        {QStringLiteral("source"), m_media->source().isEmpty() ? QStringLiteral("None") : m_media->source().fileName()},
        {QStringLiteral("volume"), m_media->kind() == QStringLiteral("audio") || m_media->kind() == QStringLiteral("video")
            ? QStringLiteral("Media %1%2%").arg(m_media->muted() ? QStringLiteral("muted · ") : QString()).arg(m_media->volume())
            : QStringLiteral("System volume unavailable")}});
}
