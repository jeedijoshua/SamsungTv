import QtQuick 2.15
import "." as Design

Item {
    id: note
    objectName: "notificationOverlay"
    property string message: ""
    property real unit: 1
    property bool reducedMotion: false
    property int quality: 1
    width: Math.min(parent.width - 108 * unit, 430 * unit)
    height: 62 * unit
    x: message ? parent.width - width - 54 * unit : parent.width + 10 * unit
    y: 94 * unit
    opacity: message ? 1 : 0
    visible: opacity > 0
    z: 30
    Behavior on x { NumberAnimation { duration: Design.MotionTokens.duration(Design.MotionTokens.notification, note.reducedMotion, note.quality); easing.type: Design.MotionTokens.easing } }
    Behavior on opacity { NumberAnimation { duration: Design.MotionTokens.duration(Design.MotionTokens.notification, note.reducedMotion, note.quality) } }
    Rectangle { anchors.fill: parent; radius: 18 * unit; color: Design.ThemeTokens.panelStrong; border.color: Design.ThemeTokens.edge; border.width: 1 }
    SystemIcon { x: 15 * unit; anchors.verticalCenter: parent.verticalCenter; width: 25 * unit; height: 25 * unit; symbol: "info" }
    Text {
        x: 49 * unit; anchors.verticalCenter: parent.verticalCenter; width: parent.width - 65 * unit
        text: note.message; color: Design.ThemeTokens.text; font.pixelSize: 12 * unit
        wrapMode: Text.WordWrap; maximumLineCount: 2; elide: Text.ElideRight
    }
}
