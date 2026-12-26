import QtQuick 2.15
import "." as Design

Item {
    id: veil
    anchors.fill: parent
    z: 24
    property bool reducedMotion: false
    property int quality: 1
    property real targetX: 0
    property real targetY: 0
    property real targetWidth: 0
    property real targetHeight: 0
    property real unit: 1
    function start(appId, index, unit) {
        animation.stop()
        returnAnimation.stop()
        veil.unit = unit
        const tileWidth = (veil.width - 2 * Design.ThemeTokens.safe * unit - 5 * 13 * unit) / 6
        artwork.x = Design.ThemeTokens.safe * unit + (index % 6) * (tileWidth + 13 * unit)
        artwork.y = (292 + Math.floor(index / 6) * 145) * unit
        artwork.width = tileWidth
        artwork.height = Design.ThemeTokens.tileHeight * unit
        artwork.opacity = 1
        artwork.artSource = "qrc:/assets/icons/" + appId + ".svg"
        artwork.visible = true
        animation.restart()
    }
    function reverse(appId, index, unit) {
        animation.stop()
        returnAnimation.stop()
        veil.unit = unit
        const tileWidth = (veil.width - 2 * Design.ThemeTokens.safe * unit - 5 * 13 * unit) / 6
        targetX = Design.ThemeTokens.safe * unit + (index % 6) * (tileWidth + 13 * unit)
        targetY = (292 + Math.floor(index / 6) * 145) * unit
        targetWidth = tileWidth
        targetHeight = Design.ThemeTokens.tileHeight * unit
        artwork.artSource = "qrc:/assets/icons/" + appId + ".svg"
        artwork.x = 0; artwork.y = 0; artwork.width = veil.width; artwork.height = veil.height
        artwork.opacity = 0.65; artwork.visible = true
        returnAnimation.restart()
    }
    function cancel() { animation.stop(); returnAnimation.stop(); artwork.visible = false }
    Rectangle {
        id: artwork
        property string artSource: ""
        visible: false
        radius: 20 * veil.unit
        color: Design.ThemeTokens.midnight
        Image {
            anchors.centerIn: parent
            width: Math.min(parent.width, 300 * veil.unit)
            height: Math.min(parent.height, 173 * veil.unit)
            source: artwork.artSource
            sourceSize.width: 320; sourceSize.height: 173
            fillMode: Image.PreserveAspectFit
            asynchronous: false
        }
    }
    SequentialAnimation {
        id: animation
        ParallelAnimation {
            NumberAnimation { target: artwork; property: "x"; to: 0; duration: Design.MotionTokens.duration(Design.MotionTokens.launch, veil.reducedMotion, veil.quality); easing.type: Design.MotionTokens.easing }
            NumberAnimation { target: artwork; property: "y"; to: 0; duration: Design.MotionTokens.duration(Design.MotionTokens.launch, veil.reducedMotion, veil.quality); easing.type: Design.MotionTokens.easing }
            NumberAnimation { target: artwork; property: "width"; to: veil.width; duration: Design.MotionTokens.duration(Design.MotionTokens.launch, veil.reducedMotion, veil.quality); easing.type: Design.MotionTokens.easing }
            NumberAnimation { target: artwork; property: "height"; to: veil.height; duration: Design.MotionTokens.duration(Design.MotionTokens.launch, veil.reducedMotion, veil.quality); easing.type: Design.MotionTokens.easing }
        }
        NumberAnimation { target: artwork; property: "opacity"; to: 0; duration: Design.MotionTokens.duration(130, veil.reducedMotion, veil.quality) }
        ScriptAction { script: artwork.visible = false }
    }
    SequentialAnimation {
        id: returnAnimation
        ParallelAnimation {
            NumberAnimation { target: artwork; property: "x"; to: veil.targetX; duration: Design.MotionTokens.duration(Design.MotionTokens.launch, veil.reducedMotion, veil.quality); easing.type: Design.MotionTokens.easing }
            NumberAnimation { target: artwork; property: "y"; to: veil.targetY; duration: Design.MotionTokens.duration(Design.MotionTokens.launch, veil.reducedMotion, veil.quality); easing.type: Design.MotionTokens.easing }
            NumberAnimation { target: artwork; property: "width"; to: veil.targetWidth; duration: Design.MotionTokens.duration(Design.MotionTokens.launch, veil.reducedMotion, veil.quality); easing.type: Design.MotionTokens.easing }
            NumberAnimation { target: artwork; property: "height"; to: veil.targetHeight; duration: Design.MotionTokens.duration(Design.MotionTokens.launch, veil.reducedMotion, veil.quality); easing.type: Design.MotionTokens.easing }
            NumberAnimation { target: artwork; property: "opacity"; to: 0; duration: Design.MotionTokens.duration(Design.MotionTokens.launch, veil.reducedMotion, veil.quality) }
        }
        ScriptAction { script: artwork.visible = false }
    }
}
