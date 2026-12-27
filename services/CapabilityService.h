#pragma once

#include <QAbstractListModel>
#include <QVector>

// Small typed catalog of what this process can actually use on the current host.
class CapabilityService final : public QAbstractListModel {
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)
public:
    enum State { Available, Unavailable, PermissionRequired, Unsupported, HardwareVerificationRequired, InitializationFailed };
    Q_ENUM(State)
    enum Role { IdRole = Qt::UserRole + 1, StateRole, ReasonRole };
    explicit CapabilityService(QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;
    int count() const { return m_items.size(); }
    Q_INVOKABLE int stateFor(const QString &id) const;
    Q_INVOKABLE QString reasonFor(const QString &id) const;
    void set(const QString &id, State state, const QString &reason);
signals:
    void countChanged();
private:
    struct Item { QString id; State state; QString reason; };
    QVector<Item> m_items;
};
