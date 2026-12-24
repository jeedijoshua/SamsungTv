#pragma once
#include <QObject>
#include <QSettings>
#include <memory>

class UserPreferences final : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool reducedMotion READ reducedMotion WRITE setReducedMotion NOTIFY changed)
public:
    explicit UserPreferences(QObject *parent = nullptr, const QString &settingsFile = {})
        : QObject(parent), m_settings(settingsFile.isEmpty()
              ? std::make_unique<QSettings>("KantOS", "KantOS")
              : std::make_unique<QSettings>(settingsFile, QSettings::IniFormat)) {}
    bool reducedMotion() const { return m_settings->value("accessibility/reducedMotion", false).toBool(); }
    void setReducedMotion(bool value) {
        if (value == reducedMotion()) return;
        m_settings->setValue("accessibility/reducedMotion", value); emit changed();
    }
signals:
    void changed();
private:
    std::unique_ptr<QSettings> m_settings;
};
