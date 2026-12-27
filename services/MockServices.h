#pragma once
#include "ServiceInterfaces.h"

// Every implementation in this file is simulated and has no hardware side effects.
class MockServices final : public IApplicationService, public IAudioService,
    public IDisplayService, public INetworkService, public IInputService,
    public IMediaService, public IStorageService, public IPowerService,
    public ISecurityService, public ISystemInfoService {
public:
    QStringList applications() const override;
    QString launch(const QString &id) override;
    int volume() const override { return m_volume; }
    bool muted() const override { return m_muted; }
    void setVolume(int value) override;
    void setMuted(bool value) override { m_muted = value; }
    bool canControlVolume() const override { return true; }
    bool canControlMute() const override { return true; }
    QString outputName() const override { return QStringLiteral("Demo output · no hardware control"); }
    QString pictureMode() const override { return m_pictureMode; }
    void setPictureMode(const QString &mode) override;
    QString status() const override { return m_wifi ? "Demo Wi-Fi enabled · disconnected" : "Demo Wi-Fi off"; }
    bool wifiEnabled() const override { return m_wifi; }
    void setWifiEnabled(bool enabled) override { m_wifi = enabled; }
    bool canControlWifi() const override { return true; }
    QStringList inputs() const override;
    QString selected() const override { return m_input; }
    void select(const QString &input) override;
    QStringList items() const override;
    QString open(const QString &id) override;
    QString summary() const override { return "Demo storage · capacity unavailable"; }
    QString request(const QString &action) override;
    bool telemetryEnabled() const override { return m_telemetry; }
    void setTelemetryEnabled(bool enabled) override { m_telemetry = enabled; }
    QString version() const override { return "KantOS Phase 1 · 0.1.0"; }
    QString platform() const override { return "macOS development prototype"; }
private:
    int m_volume = 35;
    bool m_muted = false;
    bool m_wifi = false;
    bool m_telemetry = false;
    QString m_pictureMode = "Cinema";
    QString m_input = "TV";
};
