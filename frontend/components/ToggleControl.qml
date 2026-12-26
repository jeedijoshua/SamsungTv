import QtQuick 2.15
import "." as Design

FocusSurface {
    id: control
    property string label: ""
    property string icon: "wifi"
    property bool checked: false
    property real unit: 1
    signal activated()
    radius: Design.ThemeTokens.radiusSmall * unit
    SystemIcon { x: 14 * unit; anchors.verticalCenter: parent.verticalCenter; width: 25 * unit; height: 25 * unit; symbol: control.icon }
    Text { x: 49 * unit; anchors.verticalCenter: parent.verticalCenter; text: control.label; color: Design.ThemeTokens.text; font.pixelSize: 15 * unit; font.weight: Font.Medium }
    Rectangle {
        anchors.right: parent.right; anchors.rightMargin: 14 * unit; anchors.verticalCenter: parent.verticalCenter
        width: 38 * unit; height: 22 * unit; radius: 11 * unit
        color: control.checked ? Design.ThemeTokens.accent : Design.ThemeTokens.twilight
        Rectangle {
            x: control.checked ? 18 * unit : 3 * unit; y: 3 * unit
            width: 16 * unit; height: 16 * unit; radius: 8 * unit; color: control.checked ? Design.ThemeTokens.midnight : Design.ThemeTokens.ivory
            Behavior on x { NumberAnimation { duration: Design.MotionTokens.duration(150, control.reducedMotion, control.quality); easing.type: Design.MotionTokens.easing } }
        }
    }
    MouseArea { anchors.fill: parent; onPressed: control.pressed = true; onReleased: control.pressed = false; onCanceled: control.pressed = false; onClicked: control.activated() }
}
