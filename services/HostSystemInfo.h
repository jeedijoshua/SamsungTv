#pragma once

#include <QObject>
#include "ServiceInterfaces.h"

// Read-only host facts. Refresh is explicit; no polling or subprocesses.
class HostSystemInfo final : public QObject, public ISystemInfoService {
    Q_OBJECT
    Q_PROPERTY(QString hostKind READ hostKind CONSTANT)
    Q_PROPERTY(QString operatingSystem READ operatingSystem NOTIFY changed)
    Q_PROPERTY(QString cpuArchitecture READ cpuArchitecture NOTIFY changed)
    Q_PROPERTY(QString cpuModel READ cpuModel NOTIFY changed)
    Q_PROPERTY(int cpuCores READ cpuCores NOTIFY changed)
    Q_PROPERTY(qint64 totalRam READ totalRam NOTIFY changed)
    Q_PROPERTY(qint64 availableRam READ availableRam NOTIFY changed)
    Q_PROPERTY(qint64 processMemory READ processMemory NOTIFY changed)
    Q_PROPERTY(qint64 storageCapacity READ storageCapacity NOTIFY changed)
    Q_PROPERTY(qint64 storageAvailable READ storageAvailable NOTIFY changed)
    Q_PROPERTY(qint64 uptimeSeconds READ uptimeSeconds NOTIFY changed)
    Q_PROPERTY(QString applicationVersion READ applicationVersion CONSTANT)
    Q_PROPERTY(QString backendVersion READ backendVersion CONSTANT)
public:
    explicit HostSystemInfo(QObject *parent = nullptr);
    QString version() const override { return applicationVersion(); }
    QString platform() const override { return hostKind(); }
    QString hostKind() const;
    QString operatingSystem() const { return m_os; }
    QString cpuArchitecture() const { return m_arch; }
    QString cpuModel() const { return m_cpuModel; }
    int cpuCores() const { return m_cores; }
    qint64 totalRam() const { return m_totalRam; }
    qint64 availableRam() const { return m_availableRam; }
    qint64 processMemory() const { return m_processMemory; }
    qint64 storageCapacity() const { return m_storageCapacity; }
    qint64 storageAvailable() const { return m_storageAvailable; }
    qint64 uptimeSeconds() const { return m_uptimeSeconds; }
    QString applicationVersion() const;
    QString backendVersion() const { return QStringLiteral("0.2.0-dev"); }
    Q_INVOKABLE void refresh();
signals:
    void changed();
private:
    QString m_os, m_arch, m_cpuModel;
    int m_cores = 0;
    qint64 m_totalRam = -1, m_availableRam = -1, m_processMemory = -1;
    qint64 m_storageCapacity = -1, m_storageAvailable = -1, m_uptimeSeconds = -1;
};
