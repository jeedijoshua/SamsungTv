#pragma once
#include <QObject>
#include <QSettings>
#include <QTime>
#include <QTimer>

class EnvironmentalStateManager final : public QObject {
    Q_OBJECT
    Q_PROPERTY(int selection READ selection WRITE setSelection NOTIFY changed)
    Q_PROPERTY(QString atmosphere READ atmosphere NOTIFY changed)
public:
    explicit EnvironmentalStateManager(QObject *parent = nullptr) : QObject(parent) {
        connect(&m_timer, &QTimer::timeout, this, [this] { refresh(); });
        m_timer.setInterval(60000);
        m_timer.start();
        refresh();
    }
    static QString scheduled(const QTime &time) {
        const int minute = time.hour() * 60 + time.minute();
        if (minute >= 330 && minute < 480) return "Morning";
        if (minute >= 480 && minute < 1050) return "Day";
        if (minute >= 1050 && minute < 1170) return "Evening";
        return "Night";
    }
    int selection() const { return qBound(0, m_settings.value("environment/selection", 0).toInt(), 5); }
    QString atmosphere() const { return m_atmosphere; }
    void setSelection(int value) {
        if (value < 0 || value > 5 || value == selection()) return;
        m_settings.setValue("environment/selection", value);
        refresh();
        emit changed();
    }
signals:
    void changed();
private:
    void refresh() {
        const QStringList names = {"Automatic", "Morning", "Day", "Evening", "Night", "Rain"};
        const QString next = selection() == 0 ? scheduled(QTime::currentTime()) : names.at(selection());
        if (next == m_atmosphere) return;
        m_atmosphere = next;
        emit changed();
    }
    QSettings m_settings{"KantOS", "KantOS"};
    QTimer m_timer;
    QString m_atmosphere;
};
