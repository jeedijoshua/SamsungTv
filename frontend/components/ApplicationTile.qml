import QtQuick 2.15
import "." as Design

Item {
    id: tile
    property var app
    property bool focused: false
    property bool reducedMotion: false
    property int quality: 1
    property real unit: 1
    property bool pressed: false
    signal activated(string id)
    width: Design.ThemeTokens.tileWidth * unit
    height: 132 * unit
    z: focused ? 2 : 0
    scale: pressed ? Design.MotionTokens.pressScale : (focused ? Design.MotionTokens.focusScale : 1)
    Behavior on scale { NumberAnimation { duration: Design.MotionTokens.duration(tile.pressed ? Design.MotionTokens.press : Design.MotionTokens.focus, tile.reducedMotion, tile.quality); easing.type: Design.MotionTokens.easing } }
    Rectangle {
        visible: tile.focused && tile.quality === 2
        x: 3 * unit; y: 6 * unit; width: artwork.width; height: artwork.height
        radius: Design.ThemeTokens.radiusMedium * unit; color: Design.ThemeTokens.shadow
    }
    Design.GlassSurface {
        id: artwork
        width: parent.width; height: Design.ThemeTokens.tileHeight * unit
        radius: Design.ThemeTokens.radiusMedium * unit; clip: true
        focused: tile.focused; quality: tile.quality; reducedMotion: tile.reducedMotion
        Design.GlassSurface {
            anchors.centerIn: parent; width: 78 * unit; height: width; radius: width / 2
            quality: tile.quality
            Image {
                anchors.centerIn: parent; width: 67 * unit; height: width
                source: tile.app ? (["netflix","youtube","jiohotstar","primevideo","browser","photos"].indexOf(tile.app.id) >= 0
                                   ? Design.IconRegistry.application(tile.app.id)
                                   : Design.IconRegistry.source(tile.app.id)) : ""
                sourceSize.width: 160; sourceSize.height: 160
                fillMode: Image.PreserveAspectFit
                asynchronous: true; cache: true; smooth: tile.quality !== 0
            }
        }
        Rectangle {
            anchors.fill: parent; radius: parent.radius
            color: "transparent"; border.width: tile.focused ? 1.5 * unit : 0
            border.color: Design.ThemeTokens.focus
        }
    }
    Text {
        anchors.top: artwork.bottom; anchors.topMargin: 9 * unit
        width: parent.width; horizontalAlignment: Text.AlignHCenter
        text: tile.app ? (tile.app.id === "browser" ? "Web Browser" : tile.app.name) : ""
        color: tile.focused ? Design.ThemeTokens.text : Design.ThemeTokens.muted
        font.pixelSize: 14 * unit
        font.weight: tile.focused ? Font.DemiBold : Font.Medium
        wrapMode: Text.WordWrap; maximumLineCount: 2; elide: Text.ElideRight
        opacity: tile.focused ? 1 : 0.8
        Behavior on opacity { NumberAnimation { duration: Design.MotionTokens.duration(Design.MotionTokens.focus, tile.reducedMotion, tile.quality) } }
    }
    MouseArea {
        anchors.fill: parent
        onPressed: tile.pressed = true
        onReleased: tile.pressed = false
        onCanceled: tile.pressed = false
        onClicked: if (tile.app) tile.activated(tile.app.id)
    }
}
