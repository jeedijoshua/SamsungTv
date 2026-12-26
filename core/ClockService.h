#pragma once

#include <QDateTime>
#include <QLocale>
#include <QObject>
#include <QTimer>
#include <functional>

class UserPreferences;

// One minute-aligned clock for the whole frontend. The provider permits
// deterministic midnight and timezone tests without changing system time.
class ClockService final : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString timeText READ timeText NOTIFY changed)
    Q_PROPERTY(QString dateText READ dateText NOTIFY changed)
    Q_PROPERTY(QString timezoneText READ timezoneText NOTIFY changed)
public:
    explicit ClockService(UserPreferences *preferences, QObject *parent = nullptr,
                          std::function<QDateTime()> now = {},
                          std::function<QLocale()> locale = {});
    QString timeText() const { return m_timeText; }
    QString dateText() const { return m_dateText; }
    QString timezoneText() const { return m_timezoneText; }
    Q_INVOKABLE void refresh();
    static QString formatTime(const QDateTime &now, const QLocale &locale, int format);
    static QString formatDate(const QDateTime &now, const QLocale &locale, int format);
signals:
    void changed();
private:
    UserPreferences *m_preferences;
    std::function<QDateTime()> m_now;
    std::function<QLocale()> m_locale;
    QTimer m_timer;
    QString m_timeText;
    QString m_dateText;
    QString m_timezoneText;
};
