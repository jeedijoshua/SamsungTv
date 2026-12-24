#pragma once
#include <QObject>
#include <QVariantList>
#include <QSettings>
#include <memory>
#include "ApplicationRegistry.h"

class ApplicationManager final : public QObject {
    Q_OBJECT
    Q_PROPERTY(QVariantList applications READ applications NOTIFY changed)
    Q_PROPERTY(QVariantList recent READ recent NOTIFY changed)
    Q_PROPERTY(QString message READ message NOTIFY changed)
public:
    explicit ApplicationManager(QObject *parent = nullptr, const QString &settingsFile = {});
    QVariantList applications() const;
    QVariantList recent() const;
    QString message() const { return m_message; }
    Q_INVOKABLE QString launch(const QString &id);
    Q_INVOKABLE bool move(const QString &id, int offset);
    Q_INVOKABLE void clearMessage();
    const ApplicationRegistry &registry() const { return m_registry; }
signals:
    void changed();
private:
    QVariantMap asMap(const ApplicationDescriptor &app) const;
    ApplicationRegistry m_registry;
    std::unique_ptr<QSettings> m_settings;
    QStringList m_order;
    QStringList m_recent;
    QString m_message;
};
