#include "ApplicationRegistry.h"
#include <QSet>

ApplicationRegistry::ApplicationRegistry() : m_apps({
    {"netflix", "Netflix", "N", "#bd252f", "", AppRuntime::Web, AppAvailability::Unsupported, "DRM-capable certified browser", "Network, protected media", "Unverified"},
    {"youtube", "YouTube", "▶", "#cd3839", "", AppRuntime::Web, AppAvailability::Unsupported, "Compatible web runtime", "Network", "Unverified"},
    {"jiohotstar", "JioHotstar", "JH", "#3553a7", "", AppRuntime::Web, AppAvailability::Unsupported, "DRM-capable certified browser", "Network, protected media", "Unverified"},
    {"primevideo", "Prime Video", "prime", "#276593", "", AppRuntime::Web, AppAvailability::Unsupported, "DRM-capable certified browser", "Network, protected media", "Unverified"},
    {"browser", "Google Chrome / Web Browser", "W", "#54737d", "", AppRuntime::Web, AppAvailability::Unsupported, "Sandboxed browser runtime", "Network", "Not installed"},
    {"photos", "Google Photos", "✦", "#477969", "", AppRuntime::Web, AppAvailability::Unsupported, "Compatible web runtime", "Network, account", "Unverified"},
    {"sharing", "Screen Sharing", "▣", "#426c9d", "sharing", AppRuntime::System, AppAvailability::Available, "Desktop mock only", "Local discovery when implemented", "Demo UI"},
    {"livetv", "Live TV", "TV", "#6a5d8c", "", AppRuntime::Native, AppAvailability::Unsupported, "Tuner and driver", "Tuner device", "Unsupported"},
    {"inputs", "HDMI Inputs", "HD", "#6b668f", "inputs", AppRuntime::System, AppAvailability::Available, "Desktop mock only", "Input switching when implemented", "Demo UI"},
    {"media", "Media Player", "▶", "#697d6b", "media", AppRuntime::System, AppAvailability::Available, "Desktop mock only", "Media files when implemented", "Demo UI"},
    {"files", "File Manager", "▤", "#8a7658", "files", AppRuntime::System, AppAvailability::Available, "Read-only local browser", "Files within the local user home", "Available"},
    {"settings", "Settings", "⚙", "#606b76", "settings", AppRuntime::System, AppAvailability::Available, "Built in", "Service preferences", "Available"}
}) {}

const ApplicationDescriptor *ApplicationRegistry::find(const QString &id) const {
    for (const auto &app : m_apps) if (app.id == id) return &app;
    return nullptr;
}
QStringList ApplicationRegistry::defaultOrder() const {
    QStringList result;
    for (const auto &app : m_apps) result.append(app.id);
    return result;
}
bool ApplicationRegistry::validOrder(const QStringList &order) const {
    if (order.size() != m_apps.size()) return false;
    QSet<QString> seen;
    for (const auto &id : order) {
        if (!find(id) || seen.contains(id)) return false;
        seen.insert(id);
    }
    return true;
}
