import QtQuick 2.15
import "."

Item {
    id: home
    property real unit: 1
    property var apps: []
    property var recent: []
    property int focusedIndex: 0
    property bool organizing: false
    property bool reducedMotion: false
    property bool developmentMode: false
    signal activated(string id)
    anchors.fill: parent

    Text { x: 78 * unit; y: 146 * unit; text: "Apps"; color: "#f3f7f9"; font.pixelSize: 26 * unit; font.weight: Font.DemiBold }
    Grid {
        x: 78 * unit; y: 190 * unit; width: parent.width - 156 * unit
        columns: 6; spacing: 17 * unit
        Repeater {
            model: home.apps
            delegate: Item {
                width: (home.width - 156 * unit - 5 * 17 * unit) / 6
                height: 156 * unit
                AppIcon {
                    width: parent.width; height: 113 * unit
                    app: modelData; focused: home.focusedIndex === index
                    reducedMotion: home.reducedMotion
                    onActivated: home.activated(modelData.id)
                }
                Text {
                    anchors.top: parent.top; anchors.topMargin: 119 * unit
                    width: parent.width; horizontalAlignment: Text.AlignHCenter
                    text: modelData.name; color: home.focusedIndex === index ? "#ffffff" : "#c2d0d6"
                    font.pixelSize: (modelData.id === "browser" ? 12 : 14) * unit
                    font.weight: home.focusedIndex === index ? Font.DemiBold : Font.Normal
                    wrapMode: Text.WordWrap; maximumLineCount: 2; elide: Text.ElideRight
                }
            }
        }
    }
    Text { x: 78 * unit; y: 550 * unit; text: "Recently used"; color: "#e8f0f2"; font.pixelSize: 20 * unit; font.weight: Font.DemiBold }
    Text { visible: !recent.length; x: 78 * unit; y: 585 * unit; text: "Your opened system apps will appear here"; color: "#a9bcc5"; font.pixelSize: 15 * unit }
    Row {
        x: 78 * unit; y: 585 * unit; spacing: 16 * unit
        Repeater {
            model: home.recent
            delegate: Item {
                width: 215 * unit; height: 62 * unit
                Rectangle {
                    anchors.fill: parent; radius: 10 * unit
                    color: home.focusedIndex === home.apps.length + index ? "#38546a" : "#203747"
                    border.color: home.focusedIndex === home.apps.length + index ? "#e2f5f5" : "#4b6573"
                    border.width: home.focusedIndex === home.apps.length + index ? 2 : 1
                }
                Rectangle { x: 7 * unit; y: 7 * unit; width: 48 * unit; height: 48 * unit; radius: 7 * unit; color: modelData.color
                    Text { anchors.centerIn: parent; text: modelData.monogram; color: "white"; font.pixelSize: 17 * unit; font.weight: Font.Bold }
                }
                Text { x: 66 * unit; anchors.verticalCenter: parent.verticalCenter; width: parent.width - 75 * unit; text: modelData.name; color: "#e5f1f4"; font.pixelSize: 13 * unit; elide: Text.ElideRight }
                MouseArea { anchors.fill: parent; onClicked: home.activated(modelData.id) }
            }
        }
    }
    Text { visible: developmentMode; x: 78 * unit; y: 656 * unit; text: organizing ? "ARRANGE APPS  ·  ARROWS MOVE THE SELECTED APP  ·  O FINISH" : "C  CONTROL CENTRE      O  ARRANGE APPS      F  FULLSCREEN"; color: "#829ba7"; font.pixelSize: 11 * unit; font.letterSpacing: 1 * unit }
}
