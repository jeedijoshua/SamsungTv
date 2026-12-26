#pragma once
#include <QObject>
#include <QSettings>
#include <memory>

class UserPreferences final : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool animatedWallpaper READ animatedWallpaper WRITE setAnimatedWallpaper NOTIFY changed)
    Q_PROPERTY(bool reducedMotion READ reducedMotion WRITE setReducedMotion NOTIFY changed)
    Q_PROPERTY(int graphicsQuality READ graphicsQuality WRITE setGraphicsQuality NOTIFY changed)
    Q_PROPERTY(int wallpaper READ wallpaper WRITE setWallpaper NOTIFY changed)
    Q_PROPERTY(bool videoRequested READ videoRequested NOTIFY changed)
public:
    explicit UserPreferences(QObject *parent = nullptr, const QString &settingsFile = {})
        : QObject(parent), m_settings(settingsFile.isEmpty()
              ? std::make_unique<QSettings>("KantOS", "KantOS")
              : std::make_unique<QSettings>(settingsFile, QSettings::IniFormat)) {}
    bool animatedWallpaper() const { return m_settings->value("visual/animated", true).toBool(); }
    void setAnimatedWallpaper(bool value) { m_settings->setValue("visual/animated", value); emit changed(); }
    bool reducedMotion() const { return m_settings->value("accessibility/reducedMotion", false).toBool(); }
    int graphicsQuality() const { return qBound(0, m_settings->value("visual/graphicsQuality", 1).toInt(), 2); }
    int wallpaper() const { return qBound(0, m_settings->value("visual/wallpaper", 0).toInt(), 1); }
    bool videoRequested() const { return graphicsQuality() == 2 && animatedWallpaper() && !reducedMotion(); }
    void setReducedMotion(bool value) {
        if (value == reducedMotion()) return;
        m_settings->setValue("accessibility/reducedMotion", value); emit changed();
    }
    void setGraphicsQuality(int value) {
        if (value < 0 || value > 2 || value == graphicsQuality()) return;
        m_settings->setValue("visual/graphicsQuality", value); emit changed();
    }
    void setWallpaper(int value) {
        if (value < 0 || value > 1 || value == wallpaper()) return;
        m_settings->setValue("visual/wallpaper", value); emit changed();
    }
signals:
    void changed();
private:
    std::unique_ptr<QSettings> m_settings;
};
