#pragma once

#include <QObject>
#include <QHash>
#include <QStringList>

// UI-independent navigation state. Screens own no global keyboard shortcuts.
class Navigation final : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString screen READ screen NOTIFY changed)
    Q_PROPERTY(int index READ index NOTIFY changed)
public:
    explicit Navigation(QObject *parent = nullptr);
    QString screen() const { return m_screen; }
    int index() const { return m_focus.value(m_screen, 0); }
    Q_INVOKABLE void go(const QString &screen);
    Q_INVOKABLE void back();
    Q_INVOKABLE void home();
    Q_INVOKABLE void setIndex(int index, int count);
    Q_INVOKABLE void move(const QString &direction, int count, int columns);
    Q_INVOKABLE bool validScreen(const QString &screen) const;
signals:
    void changed();
private:
    QString m_screen = QStringLiteral("boot");
    QStringList m_history;
    QHash<QString, int> m_focus;
};
