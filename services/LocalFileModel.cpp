#include "LocalFileModel.h"

#include <QDir>
#include <QFileInfo>

LocalFileModel::LocalFileModel(const QString &allowedRoot, QObject *parent) : QAbstractListModel(parent) {
    m_root = QFileInfo(allowedRoot).canonicalFilePath();
    if (m_root.isEmpty()) m_error = QStringLiteral("File browser root unavailable");
    else openDirectory(m_root);
}

bool LocalFileModel::isAllowed(const QString &canonical) const {
    return !m_root.isEmpty() && (canonical == m_root || canonical.startsWith(m_root + QDir::separator()));
}

bool LocalFileModel::openDirectory(const QString &path) {
    const QFileInfo target(path);
    const QString canonical = target.canonicalFilePath();
    if (!target.isDir() || !target.isReadable() || !isAllowed(canonical)) {
        m_error = QStringLiteral("Directory unavailable or outside allowed root");
        emit directoryChanged(); return false;
    }
    beginResetModel();
    m_entries.clear(); m_directory = canonical; m_error.clear();
    m_iterator.reset(new QDirIterator(canonical, QDir::Dirs | QDir::Files | QDir::Readable | QDir::NoDotAndDotDot));
    endResetModel(); emit directoryChanged(); emit countChanged(); return true;
}

bool LocalFileModel::goUp() { return openDirectory(QFileInfo(m_directory).dir().absolutePath()); }
QVariantMap LocalFileModel::entry(int index) const {
    if (index < 0 || index >= m_entries.size()) return {};
    const Entry &item = m_entries.at(index);
    return {{QStringLiteral("name"), item.name}, {QStringLiteral("path"), item.path},
            {QStringLiteral("directory"), item.directory}, {QStringLiteral("size"), item.size},
            {QStringLiteral("modified"), item.modified}};
}
int LocalFileModel::rowCount(const QModelIndex &parent) const { return parent.isValid() ? 0 : m_entries.size(); }
QVariant LocalFileModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= m_entries.size()) return {};
    const Entry &entry = m_entries.at(index.row());
    switch (role) {
    case NameRole: return entry.name;
    case PathRole: return entry.path;
    case DirectoryRole: return entry.directory;
    case SizeRole: return entry.size;
    case ModifiedRole: return entry.modified;
    default: return {};
    }
}
QHash<int, QByteArray> LocalFileModel::roleNames() const {
    return {{NameRole,"name"}, {PathRole,"path"}, {DirectoryRole,"directory"},
            {SizeRole,"size"}, {ModifiedRole,"modified"}};
}
bool LocalFileModel::canFetchMore(const QModelIndex &parent) const {
    return !parent.isValid() && m_iterator && m_iterator->hasNext();
}
void LocalFileModel::fetchMore(const QModelIndex &parent) {
    if (parent.isValid() || !m_iterator) return;
    QVector<Entry> batch;
    while (batch.size() < 32 && m_iterator->hasNext()) {
        m_iterator->next();
        const QFileInfo info = m_iterator->fileInfo();
        if (info.isSymLink()) continue; // Never expose a path that may resolve outside the root.
        batch.push_back({info.fileName(), info.absoluteFilePath(), info.isDir(), info.isFile() ? info.size() : -1, info.lastModified()});
    }
    if (batch.isEmpty()) { emit countChanged(); return; }
    const int first = m_entries.size();
    beginInsertRows(QModelIndex(), first, first + batch.size() - 1);
    for (const Entry &entry : batch) m_entries.push_back(entry);
    endInsertRows(); emit countChanged();
}
