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
        width: parent.width - 2 * x; height: 158 * unit
        radius: Design.ThemeTokens.radiusLarge * unit
        color: "#71242135"
        border.color: "#647d7381"
        clip: true
        Rectangle { anchors.fill: parent; radius: parent.radius; gradient: Gradient { GradientStop { position: 0; color: "#462f293c" } GradientStop { position: 1; color: "#1b111321" } } }
        Column {
            x: 31 * unit; anchors.verticalCenter: parent.verticalCenter
            spacing: 11 * unit; width: parent.width - 360 * unit
            Text { text: home.organizing ? "ARRANGE APPS" : "NOW SELECTED"; color: Design.ThemeTokens.accent; font.pixelSize: 11 * unit; font.weight: Font.DemiBold; font.letterSpacing: 2 * unit }
            Text { text: home.selectedApp ? home.selectedApp.name : "KiranLillyMinnu♡"; color: Design.ThemeTokens.text; font.pixelSize: 29 * unit; font.weight: Font.DemiBold; width: parent.width; elide: Text.ElideRight }
            Text { text: home.organizing ? "Use arrows to place this app · O to finish" : (home.selectedApp && home.selectedApp.available ? "Built-in system experience" : "Unavailable on this build · select for requirements"); color: Design.ThemeTokens.muted; font.pixelSize: 14 * unit; width: parent.width; elide: Text.ElideRight }
        }
        Image {
            anchors.right: parent.right; anchors.rightMargin: 17 * unit; anchors.verticalCenter: parent.verticalCenter
            width: 260 * unit; height: 126 * unit
            source: home.selectedApp ? "qrc:/assets/icons/" + home.selectedApp.id + ".svg" : ""
            sourceSize.width: 320; sourceSize.height: 200
            fillMode: Image.PreserveAspectCrop; asynchronous: true; cache: true
            opacity: 0.86
            Behavior on opacity { NumberAnimation { duration: Design.MotionTokens.duration(Design.MotionTokens.focus, home.reducedMotion, home.quality) } }
        }
    }
    Grid {
        x: Design.ThemeTokens.safe * unit; y: 292 * unit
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
        x: Design.ThemeTokens.safe * unit; y: 593 * unit; spacing: 16 * unit
        Text { text: "RECENT"; color: Design.ThemeTokens.accent; font.pixelSize: 11 * unit; font.weight: Font.DemiBold; font.letterSpacing: 2 * unit; anchors.verticalCenter: parent.verticalCenter }
        Text { visible: !home.recent.length; text: "Opened system apps appear here"; color: Design.ThemeTokens.muted; font.pixelSize: 14 * unit; anchors.verticalCenter: parent.verticalCenter }
    }
    Row {
        x: Design.ThemeTokens.safe * unit; y: 619 * unit; spacing: 12 * unit
        Repeater {
            model: home.recent
            delegate: FocusSurface {
                width: 215 * unit; height: 52 * unit; radius: 12 * unit
                focused: home.focusedIndex === home.apps.length + index
                reducedMotion: home.reducedMotion; quality: home.quality
                Image { x: 6 * unit; y: 6 * unit; width: 61 * unit; height: 40 * unit; source: "qrc:/assets/icons/" + modelData.id + ".svg"; sourceSize.width: 160; sourceSize.height: 100; fillMode: Image.PreserveAspectCrop; asynchronous: true }
                Text { x: 78 * unit; anchors.verticalCenter: parent.verticalCenter; width: parent.width - 88 * unit; text: modelData.name; color: Design.ThemeTokens.text; font.pixelSize: 12 * unit; elide: Text.ElideRight }
                MouseArea { anchors.fill: parent; onClicked: home.activated(modelData.id) }
            }
        }
    }
    Text { visible: home.developmentMode; x: Design.ThemeTokens.safe * unit; y: 688 * unit; text: "C  CONTROL CENTRE    O  ARRANGE    F  FULLSCREEN"; color: Design.ThemeTokens.soft; font.pixelSize: 10 * unit }
}
