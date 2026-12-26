import QtQuick 2.15
import "." as Design

Item {
    id: header
    property real unit: 1
    property string focusZone: "dock"
    property int tabIndex: 0
    property bool reducedMotion: false
    property int quality: 1
    property string timeText: ""
    property string dateText: ""
    property bool wifiEnabled: false
    property bool rain: false
    signal tabSelected(int index)
    signal statusSelected()
    width: parent.width
    height: 86 * unit

    Rectangle {
        x: 54 * unit; y: 22 * unit; width: 42 * unit; height: width; radius: width / 2
        color: Design.ThemeTokens.panel; border.width: 1; border.color: Design.ThemeTokens.accent
        Text { anchors.centerIn: parent; text: "♡"; color: Design.ThemeTokens.accent; font.pixelSize: 28 * header.unit }
    }
    Column {
        x: 106 * unit; y: 25 * unit; spacing: 2 * unit; width: 260 * unit
        Text { width: parent.width; text: "KiranLillyMinnu♡"; color: Design.ThemeTokens.text; font.pixelSize: 17 * header.unit; font.weight: Font.DemiBold; elide: Text.ElideRight }
        Text { width: parent.width; text: "Living Room TV"; color: Design.ThemeTokens.muted; font.pixelSize: 11 * header.unit }
    }
    Rectangle {
        id: tabs
        x: (header.width - width) / 2; y: 22 * unit; width: 390 * unit; height: 48 * unit
        radius: height / 2; color: Design.ThemeTokens.panelStrong
        border.width: 1; border.color: Design.ThemeTokens.edge
        Rectangle {
            x: 3 * unit + header.tabIndex * 77 * unit; y: 3 * unit
            width: 76 * unit; height: 42 * unit; radius: height / 2
            color: header.focusZone === "tabs" ? Design.ThemeTokens.rowFocused : Design.ThemeTokens.row
            border.width: header.focusZone === "tabs" ? 1 : 0
            border.color: Design.ThemeTokens.accent
            Behavior on x { NumberAnimation { duration: Design.MotionTokens.duration(200, header.reducedMotion, header.quality); easing.type: Design.MotionTokens.easing } }
        }
        Row {
            x: 3 * unit; y: 3 * unit
            Repeater {
                model: ["Home", "Streaming", "Inputs", "Media", "System"]
                delegate: Item {
                    width: 77 * header.unit; height: 42 * header.unit
                    Text { anchors.centerIn: parent; text: modelData; color: index === header.tabIndex ? Design.ThemeTokens.text : Design.ThemeTokens.muted; font.pixelSize: (modelData === "Streaming" ? 11 : 12) * header.unit; font.weight: index === header.tabIndex ? Font.DemiBold : Font.Medium }
                    MouseArea { anchors.fill: parent; onClicked: header.tabSelected(index) }
                }
            }
        }
    }
    Rectangle {
        x: header.width - width - 54 * unit; y: 18 * unit; width: 275 * unit; height: 60 * unit
        radius: 17 * unit
        color: header.focusZone === "status" ? Design.ThemeTokens.rowFocused : Design.ThemeTokens.panel
        border.width: 1; border.color: header.focusZone === "status" ? Design.ThemeTokens.focus : Design.ThemeTokens.edge
        Behavior on color { ColorAnimation { duration: Design.MotionTokens.duration(175, header.reducedMotion, header.quality) } }
        SystemIcon { x: 13 * header.unit; y: 13 * header.unit; width: 20 * header.unit; height: 20 * header.unit; symbol: header.rain ? "weather" : "wifi"; opacity: header.rain || header.wifiEnabled ? 0.95 : 0.45 }
        Text { x: 42 * header.unit; y: 5 * header.unit; width: 220 * header.unit; text: header.timeText; color: Design.ThemeTokens.text; font.pixelSize: 17 * header.unit; font.weight: Font.Medium; horizontalAlignment: Text.AlignRight; font.features: ({"tnum": 1}) }
        Text { x: 42 * header.unit; y: 31 * header.unit; width: 220 * header.unit; text: header.dateText; color: Design.ThemeTokens.muted; font.pixelSize: 10 * header.unit; horizontalAlignment: Text.AlignRight; elide: Text.ElideLeft }
        Text { x: 13 * header.unit; y: 39 * header.unit; text: header.rain ? "Rain" : (header.wifiEnabled ? "Wi-Fi · demo" : "Network · demo"); color: Design.ThemeTokens.soft; font.pixelSize: 9 * header.unit }
        MouseArea { anchors.fill: parent; onClicked: header.statusSelected() }
    }
}
