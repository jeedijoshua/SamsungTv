#pragma once

#include <QString>
#include <QStringList>

// Hardware adapters implement these narrow contracts. No UI type appears here.
struct IApplicationService { virtual ~IApplicationService() = default; virtual QStringList applications() const = 0; virtual QString launch(const QString &id) = 0; };
struct IAudioService { virtual ~IAudioService() = default; virtual int volume() const = 0; virtual bool muted() const = 0; virtual void setVolume(int value) = 0; virtual void setMuted(bool value) = 0; virtual bool canControlVolume() const { return false; } virtual bool canControlMute() const { return false; } virtual QString outputName() const { return QStringLiteral("Unavailable"); } };
struct IDisplayService { virtual ~IDisplayService() = default; virtual QString pictureMode() const = 0; virtual void setPictureMode(const QString &mode) = 0; };
struct INetworkService { virtual ~INetworkService() = default; virtual QString status() const = 0; virtual bool wifiEnabled() const = 0; virtual void setWifiEnabled(bool enabled) = 0; virtual bool canControlWifi() const { return false; } };
struct IInputService { virtual ~IInputService() = default; virtual QStringList inputs() const = 0; virtual QString selected() const = 0; virtual void select(const QString &input) = 0; };
struct IMediaService { virtual ~IMediaService() = default; virtual QStringList items() const = 0; virtual QString open(const QString &id) = 0; };
struct IStorageService { virtual ~IStorageService() = default; virtual QString summary() const = 0; };
struct IPowerService { virtual ~IPowerService() = default; virtual QString request(const QString &action) = 0; };
struct ISecurityService { virtual ~ISecurityService() = default; virtual bool telemetryEnabled() const = 0; virtual void setTelemetryEnabled(bool enabled) = 0; };
struct ISystemInfoService { virtual ~ISystemInfoService() = default; virtual QString version() const = 0; virtual QString platform() const = 0; };
struct ISystemControls { virtual ~ISystemControls() = default; virtual QString ethernetStatus() const = 0; virtual QString bluetoothStatus() const = 0; virtual QString connectedDevices() const = 0; virtual QString sleepTimerStatus() const = 0; };
