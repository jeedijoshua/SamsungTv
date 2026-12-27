#include "HostStorageService.h"

#include <QStorageInfo>
#include <QVariantMap>

HostStorageService::HostStorageService(QObject *parent) : QObject(parent) { refresh(); }

void HostStorageService::refresh() {
    QVariantList volumes;
    qint64 rootCapacity = -1, rootAvailable = -1;
    const QStorageInfo root = QStorageInfo::root();
    if (root.isValid() && root.isReady()) {
        rootCapacity = root.bytesTotal(); rootAvailable = root.bytesAvailable();
    }
    for (const QStorageInfo &volume : QStorageInfo::mountedVolumes()) {
        if (!volume.isValid() || !volume.isReady()) continue;
        volumes << QVariantMap{{QStringLiteral("name"), volume.displayName()},
                               {QStringLiteral("path"), volume.rootPath()},
                               {QStringLiteral("capacity"), volume.bytesTotal()},
                               {QStringLiteral("available"), volume.bytesAvailable()},
                               {QStringLiteral("readOnly"), volume.isReadOnly()}};
    }
    const QString summary = rootCapacity >= 0 ? QStringLiteral("Local root storage available")
                                               : QStringLiteral("Local root storage unavailable");
    if (m_volumes == volumes && m_rootCapacity == rootCapacity && m_rootAvailable == rootAvailable && m_summary == summary) return;
    m_volumes = volumes; m_rootCapacity = rootCapacity; m_rootAvailable = rootAvailable; m_summary = summary;
    emit changed();
}
