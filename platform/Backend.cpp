#include "Backend.h"

Backend::Backend(std::shared_ptr<IApplicationService> apps,
                 std::shared_ptr<IAudioService> audio,
                 std::shared_ptr<IDisplayService> display,
                 std::shared_ptr<INetworkService> network,
                 std::shared_ptr<IInputService> inputs,
                 std::shared_ptr<IMediaService> media,
                 std::shared_ptr<IStorageService> storage,
                 std::shared_ptr<IPowerService> power,
                 std::shared_ptr<ISecurityService> security,
                 std::shared_ptr<ISystemInfoService> system,
                 bool developmentMode,
                 QObject *parent)
    : QObject(parent), m_apps(std::move(apps)), m_audio(std::move(audio)),
      m_display(std::move(display)), m_network(std::move(network)),
      m_inputs(std::move(inputs)), m_media(std::move(media)),
      m_storage(std::move(storage)), m_power(std::move(power)),
      m_security(std::move(security)), m_system(std::move(system)), m_developmentMode(developmentMode) {}

void Backend::announce(const QString &message) { m_message = message; emit changed(); }
void Backend::volumeStep(int step) { if (!m_audio->canControlVolume()) { announce(QStringLiteral("System audio control unavailable")); return; } m_audio->setVolume(m_audio->volume() + step); announce((m_developmentMode ? QStringLiteral("Demo volume · ") : QStringLiteral("Volume · ")) + QString::number(volume())); }
void Backend::toggleMute() { if (!m_audio->canControlMute()) { announce(QStringLiteral("System mute control unavailable")); return; } m_audio->setMuted(!m_audio->muted()); announce(m_developmentMode ? (muted() ? QStringLiteral("Demo audio muted") : QStringLiteral("Demo audio unmuted")) : (muted() ? QStringLiteral("Audio muted") : QStringLiteral("Audio unmuted"))); }
void Backend::toggleWifi() {
    if (!m_network->canControlWifi()) { announce(QStringLiteral("Wi-Fi control unavailable · platform adapter not verified")); return; }
    m_network->setWifiEnabled(!m_network->wifiEnabled()); announce(m_network->status());
}
void Backend::toggleTelemetry() { if (!m_developmentMode) { announce(QStringLiteral("Telemetry unavailable")); return; } m_security->setTelemetryEnabled(!m_security->telemetryEnabled()); announce(telemetryEnabled() ? "Demo telemetry preference on" : "Demo telemetry preference off"); }
void Backend::selectInput(const QString &id) { if (!m_developmentMode) { announce(QStringLiteral("Input switching unavailable · hardware verification required")); return; } m_inputs->select(id); announce("Demo input · " + input() + " (no signal switch)"); }
void Backend::cyclePicture() {
    if (!m_developmentMode) { announce(QStringLiteral("Panel picture control unavailable")); return; }
    const QStringList modes = {"Cinema", "Standard", "Vivid"};
    m_display->setPictureMode(modes.at((modes.indexOf(pictureMode()) + 1) % modes.size()));
    announce("Demo picture mode · " + pictureMode());
}
void Backend::launchApp(const QString &id) { announce(m_apps->launch(id)); }
void Backend::openMedia(const QString &id) { announce(m_media->open(id)); }
void Backend::powerAction(const QString &id) { announce(m_power->request(id)); }
void Backend::clearMessage() { if (!m_message.isEmpty()) { m_message.clear(); emit changed(); } }
