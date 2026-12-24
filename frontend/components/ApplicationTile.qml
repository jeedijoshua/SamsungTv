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
    scale: pressed ? 0.98 : (focused ? Design.MotionTokens.focusScale : 1)
    Behavior on scale { NumberAnimation { duration: Design.MotionTokens.duration(tile.pressed ? Design.MotionTokens.press : Design.MotionTokens.focus, tile.reducedMotion, tile.quality); easing.type: Design.MotionTokens.easing } }
    Rectangle {
        visible: tile.focused && tile.quality === 2
        x: 5 * unit; y: 10 * unit; width: artwork.width; height: artwork.height
        radius: Design.ThemeTokens.radiusMedium * unit; color: "#66060a12"
    }
    Rectangle {
        id: artwork
        width: parent.width; height: Design.ThemeTokens.tileHeight * unit
        radius: Design.ThemeTokens.radiusMedium * unit; clip: true
        color: "#252538"
        Image {
            anchors.fill: parent
            source: tile.app ? "qrc:/assets/icons/" + tile.app.id + ".svg" : ""
            sourceSize.width: 320; sourceSize.height: 200
            fillMode: Image.PreserveAspectCrop
            asynchronous: true; cache: true; smooth: tile.quality !== 0
        }
        Rectangle {
            anchors.fill: parent; radius: parent.radius
            color: "transparent"; border.width: tile.focused ? 3 * unit : 0
            border.color: Design.ThemeTokens.focus
        }
        Rectangle {
            visible: tile.app && !tile.app.available
            anchors.right: parent.right; anchors.bottom: parent.bottom
            anchors.rightMargin: 10 * unit; anchors.bottomMargin: 10 * unit
            width: 63 * unit; height: 18 * unit; radius: 9 * unit
            color: "#cc111622"
            Text { anchors.centerIn: parent; text: "NOT READY"; color: "#f1ddd1"; font.pixelSize: 9 * unit; font.weight: Font.DemiBold }
        }
    }
    Text {
        anchors.top: artwork.bottom; anchors.topMargin: 9 * unit
        width: parent.width; horizontalAlignment: Text.AlignHCenter
        text: tile.app ? tile.app.name : ""
        color: tile.focused ? Design.ThemeTokens.text : Design.ThemeTokens.muted
        font.pixelSize: (tile.app && tile.app.id === "browser" ? 11 : 13) * unit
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
