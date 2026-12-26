#include "ApplicationManager.h"
#include <QLoggingCategory>

Q_LOGGING_CATEGORY(kantosApplications, "kantos.applications")

ApplicationManager::ApplicationManager(QObject *parent, const QString &settingsFile)
    : QObject(parent), m_settings(settingsFile.isEmpty()
          ? std::make_unique<QSettings>("KantOS", "KantOS")
          : std::make_unique<QSettings>(settingsFile, QSettings::IniFormat)) {
    m_order = m_settings->value("applications/order").toStringList();
    if (!m_registry.validOrder(m_order)) m_order = m_registry.defaultOrder();
    m_recent = m_settings->value("applications/recent").toStringList();
    for (auto it = m_recent.begin(); it != m_recent.end();) {
        if (!m_registry.find(*it) || m_registry.find(*it)->availability != AppAvailability::Available)
            it = m_recent.erase(it);
        else ++it;
    }
    m_recent.removeDuplicates();
    while (m_recent.size() > 4) m_recent.removeLast();
}
QVariantMap ApplicationManager::asMap(const ApplicationDescriptor &app) const {
    return {{"id", app.id}, {"name", app.name}, {"monogram", app.monogram},
            {"color", app.color}, {"route", app.route},
            {"available", app.availability == AppAvailability::Available},
            {"compatibility", app.compatibility}, {"requirements", app.requirements}};
}
QVariantList ApplicationManager::applications() const {
    QVariantList result;
    for (const auto &id : m_order) result.append(asMap(*m_registry.find(id)));
    return result;
}
QVariantList ApplicationManager::recent() const {
    QVariantList result;
    for (const auto &id : m_recent) result.append(asMap(*m_registry.find(id)));
    return result;
}
QString ApplicationManager::launch(const QString &id) {
    const auto *app = m_registry.find(id);
    if (!app) { qCWarning(kantosApplications, "Rejected unknown application identifier"); m_message = "Unknown application"; emit changed(); return {}; }
    if (app->availability != AppAvailability::Available) {
        qCInfo(kantosApplications, "Blocked unsupported application runtime");
        m_message = app->name + " is unavailable: " + app->requirements;
        emit changed(); return {};
    }
    m_recent.removeAll(id); m_recent.prepend(id);
    while (m_recent.size() > 4) m_recent.removeLast();
    m_settings->setValue("applications/recent", m_recent);
    qCInfo(kantosApplications, "Opened built-in application route");
    m_message.clear(); emit changed();
    return app->route;
}
bool ApplicationManager::move(const QString &id, int offset) {
    const int from = m_order.indexOf(id);
    if (from < 0 || (offset != -1 && offset != 1 && offset != -6 && offset != 6)) return false;
    const int to = from + offset;
    if (to < 0 || to >= m_order.size()) return false;
    m_order.swapItemsAt(from, to);
    m_settings->setValue("applications/order", m_order);
    emit changed(); return true;
}
void ApplicationManager::clearMessage() { if (!m_message.isEmpty()) { m_message.clear(); emit changed(); } }
