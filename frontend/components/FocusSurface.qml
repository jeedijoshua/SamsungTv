import QtQuick 2.15
import "." as Design

Rectangle {
    id: surface
    property bool focused: false
    property bool pressed: false
    property bool reducedMotion: false
    property int quality: 1
    radius: Design.ThemeTokens.radiusMedium
    color: focused ? Design.ThemeTokens.rowFocused : Design.ThemeTokens.row
    border.width: focused ? 1.5 : 1
    border.color: focused ? Design.ThemeTokens.focus : Design.ThemeTokens.edge
    scale: pressed ? Design.MotionTokens.pressScale : 1
    Behavior on scale { NumberAnimation { duration: Design.MotionTokens.duration(Design.MotionTokens.press, surface.reducedMotion, surface.quality); easing.type: Design.MotionTokens.easing } }
    Behavior on color { ColorAnimation { duration: Design.MotionTokens.duration(Design.MotionTokens.focus, surface.reducedMotion, surface.quality) } }
}
