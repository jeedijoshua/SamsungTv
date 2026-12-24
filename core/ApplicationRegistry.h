#pragma once
#include <QString>
#include <QStringList>
#include <QVector>

enum class AppRuntime { System, Native, Web, ExternalProcess };
enum class AppAvailability { Available, Unsupported };

struct ApplicationDescriptor {
    QString id;
    QString name;
    QString monogram;
    QString color;
    QString route;
    AppRuntime runtime;
    AppAvailability availability;
    QString requirements;
    QString permissions;
    QString compatibility;
};

class ApplicationRegistry final {
public:
    ApplicationRegistry();
    const QVector<ApplicationDescriptor> &all() const { return m_apps; }
    const ApplicationDescriptor *find(const QString &id) const;
    QStringList defaultOrder() const;
    bool validOrder(const QStringList &order) const;
private:
    QVector<ApplicationDescriptor> m_apps;
};
