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
    property string qrSource: ""
    property string manualUrl: ""
    property string infoText: ""
    signal activated(int index)
    anchors.fill: parent
    function iconFor(title) {
        var t = title.toLowerCase()
        if (view.heading === "Media Player") return "media"
        if (t.indexOf("remote") >= 0 || t.indexOf("phone") >= 0 || t.indexOf("pairing") >= 0) return "remote"
        if (t.indexOf("security") >= 0 || t.indexOf("privacy") >= 0 || t.indexOf("authorization") >= 0) return "shield"
        if (t.indexOf("wi-fi") >= 0 || t.indexOf("network") >= 0) return "wifi"
        if (t.indexOf("ethernet") >= 0) return "ethernet"
        if (t.indexOf("hdmi") >= 0 || t.indexOf("input") >= 0) return "hdmi"
        if (t === "av") return "av"
        if (t.indexOf("live tv") >= 0 || t === "tv") return "livetv"
        if (t.indexOf("media") >= 0) return "media"
        if (t.indexOf("file") >= 0) return "files"
        if (t.indexOf("mounted") >= 0) return "storage"
        if (t.indexOf("storage") >= 0 || t.indexOf("capacity") >= 0) return "storage"
        if (t.indexOf("picture") >= 0 || t.indexOf("display") >= 0 || t.indexOf("performance") >= 0) return "display"
        if (t.indexOf("wallpaper") >= 0) return "wallpaper"
        if (t.indexOf("volume") >= 0 || t.indexOf("sound") >= 0 || t.indexOf("audio") >= 0) return "volume"
        if (t.indexOf("mute") >= 0) return "mute"
        if (t.indexOf("sharing") >= 0 || t.indexOf("mirroring") >= 0) return "sharing"
        if (t.indexOf("weather") >= 0 || t.indexOf("environment") >= 0) return "weather"
        if (t.indexOf("time") >= 0 || t.indexOf("morning") >= 0 || t.indexOf("night") >= 0) return "timer"
        if (t.indexOf("power") >= 0 || t.indexOf("down") >= 0) return "power"
        if (t.indexOf("restart") >= 0) return "restart"
        if (t.indexOf("device") >= 0) return "devices"
        return "info"
    }
    Text { x: Design.ThemeTokens.safe * unit; y: 130 * unit; width: 208 * unit; wrapMode: Text.WordWrap; text: view.heading; color: Design.ThemeTokens.text; font.pixelSize: (view.heading === "Environment schedule" ? 26 : view.heading === "Date & time" ? 30 : Design.ThemeTokens.typeDisplay) * unit; font.weight: Font.DemiBold }
    Image { x: Design.ThemeTokens.safe * unit; y: 237 * unit; width: 188 * unit; height: 188 * unit; visible: view.qrSource !== ""; source: view.qrSource; fillMode: Image.PreserveAspectFit; smooth: false; cache: false }
    Text { x: Design.ThemeTokens.safe * unit; y: 238 * unit; width: 208 * unit; height: 254 * unit; visible: view.infoText !== ""; text: view.infoText; wrapMode: Text.Wrap; color: Design.ThemeTokens.text; font.pixelSize: 14 * unit; lineHeight: 1.45 }
    Text { x: Design.ThemeTokens.safe * unit; y: 438 * unit; width: 208 * unit; height: 128 * unit; visible: view.manualUrl !== ""; text: view.manualUrl; wrapMode: Text.WrapAnywhere; color: Design.ThemeTokens.text; font.pixelSize: 12 * unit; elide: Text.ElideRight }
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
