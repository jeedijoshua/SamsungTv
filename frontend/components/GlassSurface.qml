import QtQuick 2.15
import "." as Design

Rectangle {
    id: glass
    property bool focused: false
    property int quality: 1
    property bool reducedMotion: false
    property real materialUnit: 1
    property bool strong: false
    property bool modal: false
    readonly property bool layeredMaterial: quality === 2 || (quality === 1 && (strong || modal || focused))
    radius: Design.ThemeTokens.radiusMedium * materialUnit
    color: focused ? Design.ThemeTokens.rowFocused : (strong ? Design.ThemeTokens.panelStrong : Design.ThemeTokens.panel)
    border.width: focused ? 1.5 * materialUnit : (quality === 0 ? 0.7 * materialUnit : 1 * materialUnit)
    border.color: focused ? Design.ThemeTokens.focus : Design.ThemeTokens.edge
    gradient: layeredMaterial ? materialGradient : undefined
    Gradient {
        id: materialGradient
        GradientStop {
            position: 0
            color: glass.focused ? Design.ThemeTokens.glassFocusTop : (glass.modal ? Design.ThemeTokens.glassModalTop : glass.strong ? Design.ThemeTokens.glassStrongTop : Design.ThemeTokens.glassTop)
            Behavior on color { ColorAnimation { duration: Design.MotionTokens.duration(320, glass.reducedMotion, glass.quality) } }
        }
        GradientStop {
            position: 0.38
            color: glass.focused ? Design.ThemeTokens.glassFocusMiddle : (glass.modal ? Design.ThemeTokens.glassModalMiddle : glass.strong ? Design.ThemeTokens.glassStrongMiddle : Design.ThemeTokens.glassMiddle)
            Behavior on color { ColorAnimation { duration: Design.MotionTokens.duration(320, glass.reducedMotion, glass.quality) } }
        }
        GradientStop {
            position: 1
            color: glass.focused ? Design.ThemeTokens.glassFocusBottom : (glass.modal ? Design.ThemeTokens.glassModalBottom : glass.strong ? Design.ThemeTokens.glassStrongBottom : Design.ThemeTokens.glassBottom)
            Behavior on color { ColorAnimation { duration: Design.MotionTokens.duration(320, glass.reducedMotion, glass.quality) } }
        }
    }
    Rectangle {
        anchors.left: parent.left; anchors.right: parent.right
        anchors.leftMargin: glass.radius * 0.55; anchors.rightMargin: glass.radius * 0.55
        anchors.top: parent.top; anchors.topMargin: 1 * glass.materialUnit
        height: glass.quality === 0 ? 0 : 1 * glass.materialUnit
        radius: height / 2
        color: glass.focused ? Design.ThemeTokens.focus : Design.ThemeTokens.specular
        opacity: glass.quality === 2 ? 0.65 : 0.38
    }
    Behavior on color { ColorAnimation { duration: Design.MotionTokens.duration(280, glass.reducedMotion, glass.quality) } }
    Behavior on border.color { ColorAnimation { duration: Design.MotionTokens.duration(165, glass.reducedMotion, glass.quality) } }
}
