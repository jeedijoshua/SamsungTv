#include "RemoteInput.h"
#include <QEvent>
#include <QKeyEvent>
#include <QSet>

bool RemoteInput::submit(Source source, const QString &command, bool repeated) {
    static const QSet<QString> allowed = {
        QStringLiteral("up"), QStringLiteral("down"), QStringLiteral("left"), QStringLiteral("right"),
        QStringLiteral("select"), QStringLiteral("back"), QStringLiteral("home"),
        QStringLiteral("volumeUp"), QStringLiteral("volumeDown"), QStringLiteral("mute"),
        QStringLiteral("channelUp"), QStringLiteral("channelDown"), QStringLiteral("playPause"),
        QStringLiteral("stop"), QStringLiteral("next"), QStringLiteral("previous"),
        QStringLiteral("seekBack"), QStringLiteral("seekForward"),
        QStringLiteral("inputs"), QStringLiteral("control"), QStringLiteral("powerRequest"),
        QStringLiteral("organize"), QStringLiteral("fullscreen")
    };
    if (!allowed.contains(command)) return false;
    const bool repeatable = command == QStringLiteral("up") || command == QStringLiteral("down") ||
                            command == QStringLiteral("left") || command == QStringLiteral("right") ||
                            command == QStringLiteral("volumeUp") || command == QStringLiteral("volumeDown") ||
                            command == QStringLiteral("channelUp") || command == QStringLiteral("channelDown");
    if (repeated && !repeatable) return false;
    const QString key = QString::number(static_cast<int>(source)) + QLatin1Char(':') + command;
    const qint64 now = m_clock.elapsed();
    const auto previous = m_lastAccepted.constFind(key);
    if (previous != m_lastAccepted.cend() && now - *previous < (repeatable ? 28 : 160)) return false;
    m_lastAccepted.insert(key, now);
    emit action(command);
    return true;
}

bool RemoteInput::eventFilter(QObject *, QEvent *event) {
    if (event->type() != QEvent::KeyPress) return false;
    auto *key = static_cast<QKeyEvent *>(event);
    QString name;
    switch (key->key()) {
    case Qt::Key_Left: name = "left"; break;
    case Qt::Key_Right: name = "right"; break;
    case Qt::Key_Up: name = "up"; break;
    case Qt::Key_Down: name = "down"; break;
    case Qt::Key_Return: case Qt::Key_Enter: name = "select"; break;
    case Qt::Key_Escape: case Qt::Key_Backspace: name = "back"; break;
    case Qt::Key_Home: name = "home"; break;
    case Qt::Key_MediaPlay: case Qt::Key_MediaPause: case Qt::Key_MediaTogglePlayPause: name = "playPause"; break;
    case Qt::Key_MediaNext: name = "next"; break;
    case Qt::Key_MediaPrevious: name = "previous"; break;
    case Qt::Key_MediaStop: name = "stop"; break;
    case Qt::Key_PageUp: name = "channelUp"; break;
    case Qt::Key_PageDown: name = "channelDown"; break;
    case Qt::Key_PowerOff: name = "powerRequest"; break;
    case Qt::Key_I: name = "inputs"; break;
    case Qt::Key_M: case Qt::Key_VolumeMute: name = "mute"; break;
    case Qt::Key_C: name = "control"; break;
    case Qt::Key_O: name = "organize"; break;
    case Qt::Key_F: name = "fullscreen"; break;
    case Qt::Key_Plus: case Qt::Key_Equal: case Qt::Key_VolumeUp: name = "volumeUp"; break;
    case Qt::Key_Minus: case Qt::Key_VolumeDown: name = "volumeDown"; break;
    default: return false;
    }
    submit(Source::Keyboard, name, key->isAutoRepeat());
    return true;
}
