import QtQuick 2.15
import "." as Design

Design.GlassSurface {
    id: surface
    property bool pressed: false
    radius: Design.ThemeTokens.radiusMedium
    scale: pressed ? Design.MotionTokens.pressScale : 1
    Behavior on scale { NumberAnimation { duration: Design.MotionTokens.duration(Design.MotionTokens.press, surface.reducedMotion, surface.quality); easing.type: Design.MotionTokens.easing } }
}
