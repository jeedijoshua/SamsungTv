#pragma once

#include <QObject>
#include <QVariantList>
#include "ServiceInterfaces.h"

class HostStorageService final : public QObject, public IStorageService {
    Q_OBJECT
    Q_PROPERTY(QString statusText READ summary NOTIFY changed)
    Q_PROPERTY(QVariantList volumes READ volumes NOTIFY changed)
    Q_PROPERTY(qint64 rootCapacity READ rootCapacity NOTIFY changed)
    Q_PROPERTY(qint64 rootAvailable READ rootAvailable NOTIFY changed)
public:
    explicit HostStorageService(QObject *parent = nullptr);
    QString summary() const override { return m_summary; }
    QVariantList volumes() const { return m_volumes; }
    qint64 rootCapacity() const { return m_rootCapacity; }
    qint64 rootAvailable() const { return m_rootAvailable; }
    Q_INVOKABLE void refresh();
signals:
    void changed();
private:
    QString m_summary;
    QVariantList m_volumes;
    qint64 m_rootCapacity = -1, m_rootAvailable = -1;
};
