import QtQuick 2.15
import "." as Design

Item {
    id: home
    objectName: "homeView"
    property real unit: 1
    property var apps: []
    property var recent: []
    property int focusedIndex: 0
    property int heroIndex: 0
    property bool organizing: false
    property bool reducedMotion: false
    property int quality: 1
    property bool developmentMode: false
    property var selectedApp: heroIndex < apps.length ? apps[heroIndex] : recent[heroIndex - apps.length]
    signal activated(string id)
    anchors.fill: parent

    Rectangle {
        x: Design.ThemeTokens.safe * unit; y: 98 * unit
        width: parent.width - 2 * x; height: 122 * unit
        radius: Design.ThemeTokens.radiusLarge * unit
        color: Design.ThemeTokens.panel
        border.color: Design.ThemeTokens.edge
        clip: true
        Column {
            x: 31 * unit; anchors.verticalCenter: parent.verticalCenter
            spacing: 8 * unit; width: parent.width - 300 * unit
            Text { text: home.organizing ? "ARRANGE APPS" : "NOW SELECTED"; color: Design.ThemeTokens.accent; font.pixelSize: 11 * unit; font.weight: Font.DemiBold; font.letterSpacing: 2 * unit }
            Text { text: home.selectedApp ? (home.selectedApp.id === "browser" ? "Web Browser" : home.selectedApp.name) : "KiranLillyMinnu♡"; color: Design.ThemeTokens.text; font.pixelSize: 27 * unit; font.weight: Font.DemiBold; width: parent.width; elide: Text.ElideRight }
            Text { text: home.organizing ? "Use arrows to place this app · O to finish" : (home.selectedApp && home.selectedApp.available ? "Built-in system experience" : "Unavailable on this build · select for requirements"); color: Design.ThemeTokens.muted; font.pixelSize: 14 * unit; width: parent.width; elide: Text.ElideRight }
        }
        Image {
            anchors.right: parent.right; anchors.rightMargin: 17 * unit; anchors.verticalCenter: parent.verticalCenter
            width: 218 * unit; height: 100 * unit
            source: home.selectedApp ? "qrc:/assets/icons/" + home.selectedApp.id + ".svg" : ""
            sourceSize.width: 320; sourceSize.height: 200
            fillMode: Image.PreserveAspectCrop; asynchronous: true; cache: true
            opacity: 0.86
            Behavior on opacity { NumberAnimation { duration: Design.MotionTokens.duration(Design.MotionTokens.focus, home.reducedMotion, home.quality) } }
        }
    }
    Grid {
        x: Design.ThemeTokens.safe * unit; y: 254 * unit
        width: parent.width - 2 * x; columns: 6; spacing: 13 * unit
        Repeater {
            model: home.apps
            delegate: ApplicationTile {
                width: (home.width - 2 * Design.ThemeTokens.safe * unit - 5 * 13 * unit) / 6
                unit: home.unit; app: modelData
                focused: home.focusedIndex === index
                reducedMotion: home.reducedMotion; quality: home.quality
                onActivated: home.activated(modelData.id)
            }
        }
    }
    Row {
        x: Design.ThemeTokens.safe * unit; y: 554 * unit; spacing: 16 * unit
        Text { text: "RECENT"; color: Design.ThemeTokens.accent; font.pixelSize: 11 * unit; font.weight: Font.DemiBold; font.letterSpacing: 2 * unit; anchors.verticalCenter: parent.verticalCenter }
        Text { visible: !home.recent.length; text: "Opened system apps appear here"; color: Design.ThemeTokens.muted; font.pixelSize: 14 * unit; anchors.verticalCenter: parent.verticalCenter }
    }
    Row {
        x: Design.ThemeTokens.safe * unit; y: 580 * unit; spacing: 12 * unit
        Repeater {
            model: home.recent
            delegate: FocusSurface {
                width: 190 * unit; height: 44 * unit; radius: 12 * unit
                focused: home.focusedIndex === home.apps.length + index
                reducedMotion: home.reducedMotion; quality: home.quality
                Image { x: 5 * unit; y: 5 * unit; width: 53 * unit; height: 34 * unit; source: "qrc:/assets/icons/" + modelData.id + ".svg"; sourceSize.width: 160; sourceSize.height: 100; fillMode: Image.PreserveAspectCrop; asynchronous: true }
                Text { x: 66 * unit; anchors.verticalCenter: parent.verticalCenter; width: parent.width - 74 * unit; text: modelData.id === "browser" ? "Web Browser" : modelData.name; color: Design.ThemeTokens.text; font.pixelSize: 12 * unit; elide: Text.ElideRight }
                MouseArea { anchors.fill: parent; onClicked: home.activated(modelData.id) }
            }
        }
    }
}
