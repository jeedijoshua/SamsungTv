#pragma once
#include <QObject>
#include <QString>

// Frontend contract. A future authenticated local service may implement this API.
// This build deliberately exposes no listener, token, or pairing QR code.
class PhonePairingService final : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool available READ available CONSTANT)
    Q_PROPERTY(QString status READ status CONSTANT)
    Q_PROPERTY(QString connectedDevice READ connectedDevice CONSTANT)
    Q_PROPERTY(QString error READ error CONSTANT)
    Q_PROPERTY(int expiresInSeconds READ expiresInSeconds CONSTANT)
public:
    explicit PhonePairingService(QObject *parent = nullptr) : QObject(parent) {}
    bool available() const { return false; }
    QString status() const { return QStringLiteral("Unavailable · pairing service not installed"); }
    QString connectedDevice() const { return QStringLiteral("None"); }
    QString error() const { return QStringLiteral("Local authenticated pairing service is required"); }
    int expiresInSeconds() const { return 0; }
    Q_INVOKABLE bool beginPairing() { return false; }
    Q_INVOKABLE bool disconnect() { return false; }
    Q_INVOKABLE bool revoke() { return false; }
};
