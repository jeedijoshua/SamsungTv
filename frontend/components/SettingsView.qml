import QtQuick 2.15
import "." as Design

Item {
    id: view
    property real unit: 1
    property string heading: "Settings"
    property var rows: []
    property int focusedIndex: 0
    property bool reducedMotion: false
    property int quality: 1
    signal activated(int index)
    anchors.fill: parent
    function iconFor(title) {
        if (title.indexOf("Wi-Fi") >= 0 || title.indexOf("Network") >= 0) return "wifi"
        if (title.indexOf("Ethernet") >= 0) return "ethernet"
        if (title.indexOf("Picture") >= 0 || title.indexOf("Display") >= 0) return "display"
        if (title.indexOf("Wallpaper") >= 0) return "wallpaper"
        if (title.indexOf("Volume") >= 0 || title.indexOf("Sound") >= 0) return "volume"
        if (title.indexOf("Mute") >= 0) return "mute"
        if (title.indexOf("Sharing") >= 0 || title.indexOf("privacy") >= 0) return "sharing"
        if (title.indexOf("Power") >= 0 || title.indexOf("down") >= 0) return "power"
        if (title.indexOf("Restart") >= 0) return "restart"
        if (title.indexOf("Storage") >= 0 || title.indexOf("Media") >= 0) return "devices"
        if (title.indexOf("HDMI") >= 0) return "inputs"
        return "shield"
    }
    Text { x: Design.ThemeTokens.safe * unit; y: 130 * unit; width: 208 * unit; wrapMode: Text.WordWrap; text: view.heading; color: Design.ThemeTokens.text; font.pixelSize: (view.heading === "Environment schedule" ? 26 : view.heading === "Date & time" ? 30 : Design.ThemeTokens.typeDisplay) * unit; font.weight: Font.DemiBold }
    Text { x: Design.ThemeTokens.safe * unit; y: 300 * unit; text: "KiranLillyMinnu♡"; color: Design.ThemeTokens.accent; font.pixelSize: 11 * unit; font.letterSpacing: 2 * unit; font.weight: Font.DemiBold }
    Rectangle { x: 286 * unit; y: 113 * unit; width: 1 * unit; height: 506 * unit; color: Design.ThemeTokens.edge; opacity: 0.6 }
    Column {
        x: 320 * unit; y: 116 * unit; width: parent.width - x - Design.ThemeTokens.safe * unit
        spacing: 8 * unit
        Repeater {
            model: view.rows
            delegate: FocusSurface {
                width: parent.width; height: 58 * unit; radius: Design.ThemeTokens.radiusSmall * unit
                focused: view.focusedIndex === index
                reducedMotion: view.reducedMotion; quality: view.quality
                SystemIcon { x: 17 * unit; anchors.verticalCenter: parent.verticalCenter; width: 26 * unit; height: 26 * unit; symbol: view.iconFor(modelData.title) }
                Text { x: 60 * unit; anchors.verticalCenter: parent.verticalCenter; width: parent.width * 0.42; text: modelData.title; color: Design.ThemeTokens.text; font.pixelSize: 17 * unit; font.weight: Font.Medium; elide: Text.ElideRight }
                Text { anchors.right: parent.right; anchors.rightMargin: 19 * unit; anchors.verticalCenter: parent.verticalCenter; width: parent.width * 0.46; horizontalAlignment: Text.AlignRight; text: modelData.value || "›"; color: Design.ThemeTokens.muted; font.pixelSize: 14 * unit; elide: Text.ElideRight }
                MouseArea { anchors.fill: parent; onPressed: parent.pressed = true; onReleased: parent.pressed = false; onCanceled: parent.pressed = false; onClicked: view.activated(index) }
            }
        }
    }
}
