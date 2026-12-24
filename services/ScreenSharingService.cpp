#include "ScreenSharingService.h"
#include <QRegularExpression>
#include <QLoggingCategory>

Q_LOGGING_CATEGORY(kantosSharing, "kantos.sharing")

namespace {
class UnavailableProtocol final : public ISharingProtocolAdapter {
public:
    UnavailableProtocol(QString id, QString label, QString reason)
        : m_id(std::move(id)), m_label(std::move(label)), m_reason(std::move(reason)) {}
    QString id() const override { return m_id; }
    QString label() const override { return m_label; }
    bool available() const override { return false; }
    QString limitation() const override { return m_reason; }
private:
    QString m_id, m_label, m_reason;
};
class DesktopMockProtocol final : public ISharingProtocolAdapter {
public:
    QString id() const override { return "desktop-mock"; }
    QString label() const override { return "Desktop demo"; }
    bool available() const override { return true; }
    QString limitation() const override { return "local state simulation; no network discovery"; }
};
}

ScreenSharingService::ScreenSharingService(QObject *parent) : QObject(parent) {
    m_adapters.emplace_back(new UnavailableProtocol("airplay", "AirPlay", "UxPlay integration not installed or tested"));
    m_adapters.emplace_back(new UnavailableProtocol("miracast", "Miracast", "Wi-Fi Direct adapter not available"));
    m_adapters.emplace_back(new UnavailableProtocol("dlna", "DLNA", "Media receiver not implemented"));
    m_adapters.emplace_back(new UnavailableProtocol("cast", "Google Cast", "Receiver certification and runtime unavailable"));
    m_adapters.emplace_back(new DesktopMockProtocol());
}
QString ScreenSharingService::stateName() const {
    switch (m_state) {
    case SharingState::Unavailable: return "Unavailable";
    case SharingState::Disabled: return "Disabled";
    case SharingState::Starting: return "Starting";
    case SharingState::Discoverable: return "Discoverable · demo";
    case SharingState::AwaitingAuthorization: return "Awaiting authorization · demo";
    case SharingState::Connecting: return "Connecting · demo";
    case SharingState::Connected: return "Connected · demo";
    case SharingState::Disconnecting: return "Disconnecting · demo";
    case SharingState::Error: return "Error";
    }
    return "Unavailable";
}
QStringList ScreenSharingService::protocols() const {
    QStringList result;
    for (const auto &adapter : m_adapters) result << adapter->label() + " · " + adapter->limitation();
    return result;
}
void ScreenSharingService::transition(SharingState state) { m_state = state; qCInfo(kantosSharing, "State transition %d", static_cast<int>(state)); emit changed(); }
bool ScreenSharingService::enableDemo() {
    if (m_state != SharingState::Disabled && m_state != SharingState::Error) return false;
    m_error.clear(); transition(SharingState::Starting); transition(SharingState::Discoverable); return true;
}
void ScreenSharingService::disable() {
    if (m_state == SharingState::Disabled) return;
    m_deviceName.clear(); m_error.clear(); transition(SharingState::Disabled);
}
bool ScreenSharingService::requestConnection(const QString &device) {
    static const QRegularExpression valid("^[^\\x00-\\x1f\\x7f]{1,64}$");
    if (m_state != SharingState::Discoverable || !valid.match(device).hasMatch()) return false;
    m_deviceName = device;
    transition(SharingState::AwaitingAuthorization);
    return true;
}
bool ScreenSharingService::authorize(bool allowed) {
    if (m_state != SharingState::AwaitingAuthorization) return false;
    if (allowed) { transition(SharingState::Connecting); transition(SharingState::Connected); }
    else { m_deviceName.clear(); transition(SharingState::Discoverable); }
    return true;
}
void ScreenSharingService::disconnect() {
    if (m_state != SharingState::Connected && m_state != SharingState::Connecting && m_state != SharingState::AwaitingAuthorization) return;
    transition(SharingState::Disconnecting); m_deviceName.clear(); transition(SharingState::Discoverable);
}
bool ScreenSharingService::setReceiverName(const QString &name) {
    static const QRegularExpression valid("^[A-Za-z0-9 _-]{1,32}$");
    if (!valid.match(name).hasMatch()) return false;
    m_receiverName = name; emit changed(); return true;
}
void ScreenSharingService::fail(const QString &reason) {
    QString clean = reason.left(160);
    clean.remove(QRegularExpression("[\\x00-\\x1f\\x7f]"));
    if (clean.trimmed().isEmpty()) return;
    m_error = clean.trimmed(); m_deviceName.clear(); transition(SharingState::Error);
}
