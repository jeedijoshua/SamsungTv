#pragma once
#include <QObject>
#include "ServiceInterfaces.h"

class SystemControls final : public QObject, public ISystemControls {
    Q_OBJECT
    Q_PROPERTY(QString ethernetStatus READ ethernetStatus CONSTANT)
    Q_PROPERTY(QString bluetoothStatus READ bluetoothStatus CONSTANT)
    Q_PROPERTY(QString connectedDevices READ connectedDevices CONSTANT)
    Q_PROPERTY(QString sleepTimerStatus READ sleepTimerStatus CONSTANT)
public:
    explicit SystemControls(QObject *parent = nullptr) : QObject(parent) {}
    QString ethernetStatus() const override { return "Unavailable · no adapter"; }
    QString bluetoothStatus() const override { return "Unavailable · no adapter"; }
    QString connectedDevices() const override { return "None · no device service"; }
    QString sleepTimerStatus() const override { return "Unavailable · no power scheduler"; }
};
