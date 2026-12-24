#pragma once
#include <QObject>
#include <QStringList>
#include <memory>
#include <vector>

enum class SharingState { Unavailable, Disabled, Starting, Discoverable, AwaitingAuthorization, Connecting, Connected, Disconnecting, Error };

struct IScreenSharingService {
    virtual ~IScreenSharingService() = default;
    virtual SharingState state() const = 0;
    virtual QString receiverName() const = 0;
    virtual QString deviceName() const = 0;
    virtual bool discoverable() const = 0;
    virtual bool requestConnection(const QString &device) = 0;
    virtual bool authorize(bool allowed) = 0;
    virtual void disconnect() = 0;
};

class ISharingProtocolAdapter {
public:
    virtual ~ISharingProtocolAdapter() = default;
    virtual QString id() const = 0;
    virtual QString label() const = 0;
    virtual bool available() const = 0;
    virtual QString limitation() const = 0;
};

class ScreenSharingService final : public QObject, public IScreenSharingService {
    Q_OBJECT
    Q_PROPERTY(QString state READ stateName NOTIFY changed)
    Q_PROPERTY(QString receiverName READ receiverName NOTIFY changed)
    Q_PROPERTY(QString deviceName READ deviceName NOTIFY changed)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY changed)
    Q_PROPERTY(bool discoverable READ discoverable NOTIFY changed)
    Q_PROPERTY(bool authorizationRequired READ authorizationRequired CONSTANT)
public:
    explicit ScreenSharingService(QObject *parent = nullptr);
    QString stateName() const;
    SharingState state() const override { return m_state; }
    QString receiverName() const override { return m_receiverName; }
    QString deviceName() const override { return m_deviceName; }
    QString errorMessage() const { return m_error; }
    bool discoverable() const override { return m_state == SharingState::Discoverable || m_state == SharingState::AwaitingAuthorization || m_state == SharingState::Connecting || m_state == SharingState::Connected; }
    bool authorizationRequired() const { return true; }
    Q_INVOKABLE QStringList protocols() const;
    Q_INVOKABLE bool enableDemo();
    Q_INVOKABLE void disable();
    Q_INVOKABLE bool requestConnection(const QString &device) override;
    Q_INVOKABLE bool authorize(bool allowed) override;
    Q_INVOKABLE void disconnect() override;
    Q_INVOKABLE bool setReceiverName(const QString &name);
    Q_INVOKABLE void fail(const QString &reason);
signals:
    void changed();
private:
    void transition(SharingState state);
    std::vector<std::unique_ptr<ISharingProtocolAdapter>> m_adapters;
    SharingState m_state = SharingState::Disabled;
    QString m_receiverName = "KiranLillyMinnu♡ Demo Receiver";
    QString m_deviceName;
    QString m_error;
};
