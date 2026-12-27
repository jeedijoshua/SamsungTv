#pragma once

#include <QAbstractListModel>
#include <QDateTime>
#include <QDirIterator>
#include <memory>

// Incremental, read-only browser rooted at a single allowed local directory.
class LocalFileModel final : public QAbstractListModel {
    Q_OBJECT
    Q_PROPERTY(QString rootPath READ rootPath CONSTANT)
    Q_PROPERTY(QString directory READ directory NOTIFY directoryChanged)
    Q_PROPERTY(QString error READ error NOTIFY directoryChanged)
    Q_PROPERTY(int count READ count NOTIFY countChanged)
    Q_PROPERTY(bool hasMore READ hasMore NOTIFY countChanged)
public:
    enum Roles { NameRole = Qt::UserRole + 1, PathRole, DirectoryRole, SizeRole, ModifiedRole };
    explicit LocalFileModel(const QString &allowedRoot, QObject *parent = nullptr);
    QString rootPath() const { return m_root; }
    QString directory() const { return m_directory; }
    QString error() const { return m_error; }
    int count() const { return m_entries.size(); }
    bool hasMore() const { return m_iterator && m_iterator->hasNext(); }
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;
    bool canFetchMore(const QModelIndex &parent) const override;
    void fetchMore(const QModelIndex &parent) override;
    Q_INVOKABLE bool openDirectory(const QString &path);
    Q_INVOKABLE bool goUp();
    Q_INVOKABLE void loadNextBatch() { fetchMore(QModelIndex()); }
    Q_INVOKABLE QVariantMap entry(int index) const;
signals:
    void directoryChanged();
    void countChanged();
private:
    struct Entry { QString name, path; bool directory; qint64 size; QDateTime modified; };
    QString m_root, m_directory, m_error;
    QVector<Entry> m_entries;
    std::unique_ptr<QDirIterator> m_iterator;
    bool isAllowed(const QString &canonical) const;
};
