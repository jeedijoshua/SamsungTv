#include "Navigation.h"
#include <QtGlobal>

Navigation::Navigation(QObject *parent) : QObject(parent) {}

bool Navigation::validScreen(const QString &screen) const {
    static const QStringList screens = {
        "boot", "home", "applications", "inputs", "media", "quickSettings",
        "settings", "network", "picture", "sound", "storage", "system",
        "security", "power", "sharing", "controlCentre", "remoteDevices", "remotePairing", "remoteAuthorized", "environmentSchedule", "weather", "dateTime", "streaming", "systemMore", "files"
    };
    return screens.contains(screen);
}

void Navigation::go(const QString &screen) {
    if (!validScreen(screen) || screen == m_screen) return;
    if (m_screen != "boot") m_history.append(m_screen);
    m_screen = screen;
    emit changed();
}

void Navigation::back() {
    if (m_history.isEmpty()) { home(); return; }
    m_screen = m_history.takeLast();
    emit changed();
}

void Navigation::home() {
    if (m_screen == "home" && m_history.isEmpty()) return;
    m_history.clear();
    m_screen = "home";
    emit changed();
}

void Navigation::setIndex(int index, int count) {
    const int next = qBound(0, index, qMax(0, count - 1));
    if (next == this->index()) return;
    m_focus.insert(m_screen, next);
    emit changed();
}

void Navigation::move(const QString &direction, int count, int columns) {
    if (count <= 0) return;
    const int current = qBound(0, index(), count - 1);
    const int stride = qMax(1, columns);
    int next = current;
    if (direction == "left") next = qMax(0, current - 1);
    else if (direction == "right") next = qMin(count - 1, current + 1);
    else if (direction == "up") next = qMax(0, current - stride);
    else if (direction == "down") next = qMin(count - 1, current + stride);
    setIndex(next, count);
}
