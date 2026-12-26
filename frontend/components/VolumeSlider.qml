import QtQuick 2.15
import "." as Design

FocusSurface {
    id: slider
    property int value: 0
    property real unit: 1
    signal adjusted(int step)
    radius: Design.ThemeTokens.radiusSmall * unit
    SystemIcon { x: 15 * unit; y: 15 * unit; width: 25 * unit; height: 25 * unit; symbol: "volume" }
    Text { x: 52 * unit; y: 16 * unit; text: "Volume"; color: Design.ThemeTokens.text; font.pixelSize: 15 * unit; font.weight: Font.Medium }
    Text { anchors.right: parent.right; anchors.rightMargin: 16 * unit; y: 16 * unit; text: slider.value + " · demo"; color: Design.ThemeTokens.muted; font.pixelSize: 12 * unit }
    Rectangle {
        x: 52 * unit; y: 47 * unit; width: parent.width - 69 * unit; height: 5 * unit; radius: height / 2; color: Design.ThemeTokens.twilight
        Rectangle { width: parent.width * Math.max(0, Math.min(1, slider.value / 100)); height: parent.height; radius: height / 2; color: Design.ThemeTokens.accent
            Behavior on width { NumberAnimation { duration: Design.MotionTokens.duration(150, slider.reducedMotion, slider.quality) } }
        }
    }
    MouseArea {
        anchors.fill: parent
        onPressed: slider.pressed = true
        onReleased: slider.pressed = false
        onCanceled: slider.pressed = false
        onClicked: slider.adjusted(mouse.x > slider.width / 2 ? 5 : -5)
    }
}
