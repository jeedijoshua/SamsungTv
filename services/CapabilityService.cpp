#include "CapabilityService.h"

CapabilityService::CapabilityService(QObject *parent) : QAbstractListModel(parent) {
    set(QStringLiteral("systemInfo"), Available, QStringLiteral("Native read-only host APIs"));
    set(QStringLiteral("networkSnapshot"), Available, QStringLiteral("Qt interface enumeration"));
    set(QStringLiteral("storageSnapshot"), Available, QStringLiteral("Qt mounted-volume metadata"));
    set(QStringLiteral("fileBrowser"), Available, QStringLiteral("Read-only local home root"));
    set(QStringLiteral("wifiControl"), HardwareVerificationRequired, QStringLiteral("No verified platform manager"));
    set(QStringLiteral("hdmiInput"), HardwareVerificationRequired, QStringLiteral("Vendor driver interface unverified"));
    set(QStringLiteral("liveTv"), HardwareVerificationRequired, QStringLiteral("Tuner interface unverified"));
    set(QStringLiteral("samsungIr"), HardwareVerificationRequired, QStringLiteral("Receiver key path unverified"));
    set(QStringLiteral("panelControl"), HardwareVerificationRequired, QStringLiteral("Backlight and display ABI unverified"));
    set(QStringLiteral("phoneRemote"), Unavailable, QStringLiteral("Disabled; approval UI and transport verification pending"));
    set(QStringLiteral("screenMirroring"), Unsupported, QStringLiteral("No authorized receiver installed"));
    set(QStringLiteral("streamingRuntime"), Unsupported, QStringLiteral("No certified browser or DRM runtime"));
    set(QStringLiteral("localMedia"), Unavailable, QStringLiteral("Local player integration pending"));
}

int CapabilityService::rowCount(const QModelIndex &parent) const { return parent.isValid() ? 0 : m_items.size(); }
QVariant CapabilityService::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= m_items.size()) return {};
    const Item &item = m_items.at(index.row());
    if (role == IdRole) return item.id;
    if (role == StateRole) return int(item.state);
    if (role == ReasonRole) return item.reason;
    return {};
}
QHash<int, QByteArray> CapabilityService::roleNames() const {
    return {{IdRole, "id"}, {StateRole, "state"}, {ReasonRole, "reason"}};
}
int CapabilityService::stateFor(const QString &id) const {
    for (const Item &item : m_items) if (item.id == id) return item.state;
    return Unavailable;
}
QString CapabilityService::reasonFor(const QString &id) const {
    for (const Item &item : m_items) if (item.id == id) return item.reason;
    return QStringLiteral("Unknown capability");
}
void CapabilityService::set(const QString &id, State state, const QString &reason) {
    if (id.isEmpty()) return;
    for (int i = 0; i < m_items.size(); ++i) {
        Item &item = m_items[i];
        if (item.id != id) continue;
        if (item.state == state && item.reason == reason) return;
        item.state = state; item.reason = reason;
        emit dataChanged(index(i), index(i), {StateRole, ReasonRole});
        return;
    }
    const int row = m_items.size();
    beginInsertRows(QModelIndex(), row, row);
    m_items.push_back({id, state, reason});
    endInsertRows(); emit countChanged();
}
