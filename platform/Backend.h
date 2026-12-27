#pragma once
#include <QObject>
#include <memory>
#include "services/ServiceInterfaces.h"

class Backend final : public QObject {
    Q_OBJECT
    Q_PROPERTY(int volume READ volume NOTIFY changed)
    Q_PROPERTY(bool muted READ muted NOTIFY changed)
    Q_PROPERTY(bool audioControlAvailable READ audioControlAvailable NOTIFY changed)
    Q_PROPERTY(bool muteControlAvailable READ muteControlAvailable NOTIFY changed)
    Q_PROPERTY(QString audioOutput READ audioOutput NOTIFY changed)
    Q_PROPERTY(bool wifiEnabled READ wifiEnabled NOTIFY changed)
    Q_PROPERTY(bool wifiControlAvailable READ wifiControlAvailable CONSTANT)
    Q_PROPERTY(bool telemetryEnabled READ telemetryEnabled NOTIFY changed)
    Q_PROPERTY(QString input READ input NOTIFY changed)
    Q_PROPERTY(QString pictureMode READ pictureMode NOTIFY changed)
    Q_PROPERTY(QString message READ message NOTIFY changed)
public:
    explicit Backend(std::shared_ptr<IApplicationService> apps,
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
                     QObject *parent = nullptr);
    int volume() const { return m_audio->volume(); }
    bool muted() const { return m_audio->muted(); }
    bool audioControlAvailable() const { return m_audio->canControlVolume(); }
    bool muteControlAvailable() const { return m_audio->canControlMute(); }
    QString audioOutput() const { return m_audio->outputName(); }
    bool wifiEnabled() const { return m_network->wifiEnabled(); }
    bool wifiControlAvailable() const { return m_network->canControlWifi(); }
    bool telemetryEnabled() const { return m_security->telemetryEnabled(); }
    QString input() const { return m_inputs->selected(); }
    QString pictureMode() const { return m_display->pictureMode(); }
    QString message() const { return m_message; }
    Q_INVOKABLE void volumeStep(int step);
    Q_INVOKABLE void toggleMute();
    Q_INVOKABLE void toggleWifi();
    Q_INVOKABLE void toggleTelemetry();
    Q_INVOKABLE void selectInput(const QString &id);
    Q_INVOKABLE void cyclePicture();
    Q_INVOKABLE void launchApp(const QString &id);
    Q_INVOKABLE void openMedia(const QString &id);
    Q_INVOKABLE void powerAction(const QString &id);
    Q_INVOKABLE void clearMessage();
    Q_INVOKABLE void playbackUnavailable() { announce(QStringLiteral("Playback unavailable · no media runtime installed")); }
signals:
    void changed();
private:
    std::shared_ptr<IApplicationService> m_apps;
    std::shared_ptr<IAudioService> m_audio;
    std::shared_ptr<IDisplayService> m_display;
    std::shared_ptr<INetworkService> m_network;
    std::shared_ptr<IInputService> m_inputs;
    std::shared_ptr<IMediaService> m_media;
    std::shared_ptr<IStorageService> m_storage;
    std::shared_ptr<IPowerService> m_power;
    std::shared_ptr<ISecurityService> m_security;
    std::shared_ptr<ISystemInfoService> m_system;
    bool m_developmentMode = false;
    QString m_message;
    void announce(const QString &message);
};
