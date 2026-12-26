#include "RemoteInput.h"
#include <QEvent>
#include <QKeyEvent>

bool RemoteInput::eventFilter(QObject *, QEvent *event) {
    if (event->type() != QEvent::KeyPress) return false;
    auto *key = static_cast<QKeyEvent *>(event);
    if (key->isAutoRepeat() && (key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter)) return true;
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
    case Qt::Key_I: name = "inputs"; break;
    case Qt::Key_M: case Qt::Key_VolumeMute: name = "mute"; break;
    case Qt::Key_C: name = "control"; break;
    case Qt::Key_O: name = "organize"; break;
    case Qt::Key_F: name = "fullscreen"; break;
    case Qt::Key_Plus: case Qt::Key_Equal: case Qt::Key_VolumeUp: name = "volumeUp"; break;
    case Qt::Key_Minus: case Qt::Key_VolumeDown: name = "volumeDown"; break;
    default: return false;
    }
    emit action(name);
    return true;
}
