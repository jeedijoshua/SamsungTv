#pragma once
#include <QObject>
#include <QElapsedTimer>
#include <QHash>

class RemoteInput final : public QObject {
    Q_OBJECT
public:
    enum class Source { Keyboard, Evdev, AuthenticatedLan };
    explicit RemoteInput(QObject *parent = nullptr) : QObject(parent) { m_clock.start(); }
    bool eventFilter(QObject *watched, QEvent *event) override;
    bool submit(Source source, const QString &command, bool repeated = false);
signals:
    void action(const QString &name);
private:
    QElapsedTimer m_clock;
    QHash<QString, qint64> m_lastAccepted;
};
