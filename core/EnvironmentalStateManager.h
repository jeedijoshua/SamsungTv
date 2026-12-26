#pragma once
#include <QObject>
#include <QSettings>
#include <QTime>
#include <QTimer>
#include <memory>

class EnvironmentalStateManager final : public QObject {
    Q_OBJECT
    Q_PROPERTY(int selection READ selection WRITE setSelection NOTIFY changed)
    Q_PROPERTY(QString atmosphere READ atmosphere NOTIFY changed)
    Q_PROPERTY(int morningMinute READ morningMinute WRITE setMorningMinute NOTIFY changed)
    Q_PROPERTY(int dayMinute READ dayMinute WRITE setDayMinute NOTIFY changed)
    Q_PROPERTY(int eveningMinute READ eveningMinute WRITE setEveningMinute NOTIFY changed)
    Q_PROPERTY(int nightMinute READ nightMinute WRITE setNightMinute NOTIFY changed)
public:
    explicit EnvironmentalStateManager(QObject *parent = nullptr, const QString &settingsFile = {}) : QObject(parent),
        storage(settingsFile.isEmpty() ? std::make_unique<QSettings>("KantOS", "KantOS") : std::make_unique<QSettings>(settingsFile, QSettings::IniFormat)), m_settings(*storage) {
        connect(&m_timer, &QTimer::timeout, this, [this] { refresh(); });
        m_timer.setInterval(60000);
        m_timer.start();
        refresh();
    }
    static QString scheduled(const QTime &time) {
        return scheduled(time, 330, 480, 1050, 1170);
    }
    static QString scheduled(const QTime &time, int morning, int day, int evening, int night) {
        const int minute = time.hour() * 60 + time.minute();
        if (minute >= morning && minute < day) return "Morning";
        if (minute >= day && minute < evening) return "Day";
        if (minute >= evening && minute < night) return "Evening";
        return "Night";
    }
    int morningMinute() const { return minute("morning", 330); }
    int dayMinute() const { return minute("day", 480); }
    int eveningMinute() const { return minute("evening", 1050); }
    int nightMinute() const { return minute("night", 1170); }
    void setMorningMinute(int value) { setBoundary("morning", value); }
    void setDayMinute(int value) { setBoundary("day", value); }
    void setEveningMinute(int value) { setBoundary("evening", value); }
    void setNightMinute(int value) { setBoundary("night", value); }
    Q_INVOKABLE void stepBoundary(const QString &name, int delta) {
        const int current = name == "morning" ? morningMinute() : name == "day" ? dayMinute() : name == "evening" ? eveningMinute() : name == "night" ? nightMinute() : -1;
        if (current >= 0) setBoundary(name, (current + delta + 1440) % 1440);
    }
    int selection() const { return qBound(0, m_settings.value("environment/selection", 0).toInt(), 5); }
    QString atmosphere() const { return m_atmosphere; }
    void setWeatherRain(bool value) { m_weatherRain = value; refresh(); }
    void setSelection(int value) {
        if (value < 0 || value > 5 || value == selection()) return;
        m_settings.setValue("environment/selection", value);
        refresh();
        emit changed();
    }
signals:
    void changed();
private:
    int minute(const QString &name, int fallback) const {
        const int value = m_settings.value("environment/schedule/" + name, fallback).toInt();
        return value >= 0 && value < 1440 ? value : fallback;
    }
    void setBoundary(const QString &name, int value) {
        if (value < 0 || value >= 1440) return;
        int morning = morningMinute(), day = dayMinute(), evening = eveningMinute(), night = nightMinute();
        if (name == "morning") morning = value;
        else if (name == "day") day = value;
        else if (name == "evening") evening = value;
        else if (name == "night") night = value;
        else return;
        if (!(morning < day && day < evening && evening < night)) return;
        m_settings.setValue("environment/schedule/" + name, value);
        refresh(); emit changed();
    }
    void refresh() {
        const QStringList names = {"Automatic", "Morning", "Day", "Evening", "Night", "Rain"};
        const QString next = selection() == 0 ? (m_weatherRain ? QStringLiteral("Rain") : scheduled(QTime::currentTime(), morningMinute(), dayMinute(), eveningMinute(), nightMinute())) : names.at(selection());
        if (next == m_atmosphere) return;
        m_atmosphere = next;
        emit changed();
    }
    std::unique_ptr<QSettings> storage;
    QSettings &m_settings;
    QTimer m_timer;
    QString m_atmosphere;
    bool m_weatherRain = false;
};
