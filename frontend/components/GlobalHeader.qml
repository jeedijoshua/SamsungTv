import QtQuick 2.15
import "." as Design

Item {
    id: header
    objectName: "globalHeader"
    property real unit: 1
    property string focusZone: "dock"
    property int tabIndex: 0
    property bool reducedMotion: false
    property int quality: 1
    property string timeText: ""
    property string dateText: ""
    property bool wifiEnabled: false
    property string networkLabel: "Offline"
    property bool rain: false
    signal tabSelected(int index)
    signal statusSelected()
    width: parent.width
    height: 86 * unit

    Design.GlassSurface {
        x: 54 * unit; y: 22 * unit; width: 42 * unit; height: width; radius: width / 2
        quality: header.quality
        Text { anchors.centerIn: parent; text: "♡"; color: Design.ThemeTokens.accent; font.pixelSize: 28 * header.unit }
    }
    Text {
        x: 106 * unit; y: 22 * unit; width: 300 * unit; height: 42 * unit
        verticalAlignment: Text.AlignVCenter
        text: "KiranLillyMinnu♡"; color: Design.ThemeTokens.text
        font.pixelSize: 18 * header.unit; font.weight: Font.DemiBold; elide: Text.ElideRight
    }
    Design.GlassSurface {
        id: tabs
        x: (header.width - width) / 2; y: 22 * unit; width: 390 * unit; height: 48 * unit
        radius: height / 2; strong: true; quality: header.quality
        Design.GlassSurface {
            x: 3 * unit + header.tabIndex * 77 * unit; y: 3 * unit
            width: 76 * unit; height: 42 * unit; radius: height / 2
            focused: header.focusZone === "tabs"; quality: header.quality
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
    Design.GlassSurface {
        x: header.width - width - 54 * unit; y: 19 * unit; width: 275 * unit; height: 58 * unit
        radius: 17 * unit
        focused: header.focusZone === "status"; quality: header.quality; reducedMotion: header.reducedMotion
        SystemIcon { x: 13 * header.unit; y: 13 * header.unit; width: 20 * header.unit; height: 20 * header.unit; symbol: header.rain ? "weather" : "wifi"; opacity: header.rain || header.wifiEnabled ? 0.95 : 0.45 }
        Text { x: 42 * header.unit; y: 3 * header.unit; width: 220 * header.unit; text: header.timeText; color: Design.ThemeTokens.text; font.pixelSize: 17 * header.unit; font.weight: Font.Medium; horizontalAlignment: Text.AlignRight; font.features: ({"tnum": 1}) }
        Text { x: 42 * header.unit; y: 30 * header.unit; width: 220 * header.unit; text: header.dateText; color: Design.ThemeTokens.muted; font.pixelSize: 10 * header.unit; horizontalAlignment: Text.AlignRight; elide: Text.ElideLeft }
        Text { x: 13 * header.unit; y: 39 * header.unit; text: header.rain ? "Rain" : header.networkLabel; color: Design.ThemeTokens.soft; font.pixelSize: 9 * header.unit; width: 116 * header.unit; elide: Text.ElideRight }
        MouseArea { anchors.fill: parent; onClicked: header.statusSelected() }
    }
}
