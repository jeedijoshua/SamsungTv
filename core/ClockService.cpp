#include "ClockService.h"
#include "UserPreferences.h"
#include <QTimeZone>

ClockService::ClockService(UserPreferences *preferences, QObject *parent,
                           std::function<QDateTime()> now, std::function<QLocale()> locale)
    : QObject(parent), m_preferences(preferences),
      m_now(now ? std::move(now) : [] { return QDateTime::currentDateTime(); }),
      m_locale(locale ? std::move(locale) : [] { return QLocale::system(); }) {
    m_timer.setSingleShot(true);
    connect(&m_timer, &QTimer::timeout, this, &ClockService::refresh);
    connect(m_preferences, &UserPreferences::changed, this, &ClockService::refresh);
    refresh();
}

QString ClockService::formatTime(const QDateTime &now, const QLocale &locale, int format) {
    if (format == 1) return locale.toString(now.time(), QStringLiteral("h:mm AP"));
    if (format == 2) return locale.toString(now.time(), QStringLiteral("HH:mm"));
    return locale.toString(now.time(), QLocale::ShortFormat);
}

QString ClockService::formatDate(const QDateTime &now, const QLocale &locale, int format) {
    if (format == 1) return locale.toString(now.date(), QLocale::ShortFormat);
    if (format == 2) return locale.toString(now.date(), QLocale::LongFormat);
    return locale.toString(now.date(), QStringLiteral("dddd, d MMMM"));
}

void ClockService::refresh() {
    const QDateTime now = m_now();
    const QLocale locale = m_locale();
    const QString time = formatTime(now, locale, m_preferences->timeFormat());
    const QString date = formatDate(now, locale, m_preferences->dateFormat());
    const QString zone = now.timeZoneAbbreviation();
    if (time != m_timeText || date != m_dateText || zone != m_timezoneText) {
        m_timeText = time;
        m_dateText = date;
        m_timezoneText = zone;
        emit changed();
    }
    // Align with the next minute, including midnight and system-zone changes.
    const int remaining = (60 - now.time().second()) * 1000 - now.time().msec();
    m_timer.start(qMax(50, remaining + 50));
}
