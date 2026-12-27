#pragma once

#include "ServiceInterfaces.h"

// Production-safe fallback until a verified platform adapter exists.
// Commands deliberately have no device side effects.
class UnavailableServices final : public IApplicationService, public IAudioService,
    public IDisplayService, public INetworkService, public IInputService,
    public IMediaService, public IStorageService, public IPowerService,
    public ISecurityService, public ISystemInfoService {
public:
    QStringList applications() const override { return {}; }
    QString launch(const QString &) override { return QStringLiteral("Application runtime unavailable"); }
    int volume() const override { return 0; }
    bool muted() const override { return false; }
    void setVolume(int) override {}
    void setMuted(bool) override {}
    QString pictureMode() const override { return QStringLiteral("Unavailable"); }
    void setPictureMode(const QString &) override {}
    QString status() const override { return QStringLiteral("Network adapter unavailable"); }
    bool wifiEnabled() const override { return false; }
    void setWifiEnabled(bool) override {}
    QStringList inputs() const override { return {}; }
    QString selected() const override { return QStringLiteral("Unavailable"); }
    void select(const QString &) override {}
    QStringList items() const override { return {}; }
    QString open(const QString &) override { return QStringLiteral("Media service unavailable"); }
    QString summary() const override { return QStringLiteral("Storage service unavailable"); }
    QString request(const QString &) override { return QStringLiteral("Power control unavailable"); }
    bool telemetryEnabled() const override { return false; }
    void setTelemetryEnabled(bool) override {}
    QString version() const override { return QStringLiteral("KantOS 0.1.0"); }
    QString platform() const override { return QStringLiteral("Hardware verification required"); }
};
