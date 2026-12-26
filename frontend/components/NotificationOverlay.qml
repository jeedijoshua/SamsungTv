import QtQuick 2.15
import "." as Design

Item {
    id: note
    property string message: ""
    property real unit: 1
    property bool reducedMotion: false
    property int quality: 1
    width: Math.min(parent.width - 140 * unit, 520 * unit)
    height: 52 * unit
    x: (parent.width - width) / 2
    y: message ? 36 * unit : -70 * unit
    opacity: message ? 1 : 0
    visible: opacity > 0
    z: 30
    Behavior on y { NumberAnimation { duration: Design.MotionTokens.duration(Design.MotionTokens.notification, note.reducedMotion, note.quality); easing.type: Design.MotionTokens.easing } }
    Behavior on opacity { NumberAnimation { duration: Design.MotionTokens.duration(Design.MotionTokens.notification, note.reducedMotion, note.quality) } }
    Rectangle { anchors.fill: parent; radius: 26 * unit; color: Design.ThemeTokens.panelStrong; border.color: Design.ThemeTokens.edge; border.width: 1 }
    SystemIcon { x: 16 * unit; anchors.verticalCenter: parent.verticalCenter; width: 22 * unit; height: 22 * unit; symbol: "shield" }
    Text { x: 48 * unit; anchors.verticalCenter: parent.verticalCenter; width: parent.width - 66 * unit; text: note.message; color: Design.ThemeTokens.text; font.pixelSize: 13 * unit; elide: Text.ElideRight }
}
