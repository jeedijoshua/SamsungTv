import QtQuick 2.15
import "." as Design

Item {
    id: view
    property real unit: 1
    property int focusedIndex: 0
    property var service
    property bool reducedMotion: false
    property int quality: 1
    signal activated(int index)
    anchors.fill: parent
    Text { x: Design.ThemeTokens.safe * unit; y: 92 * unit; text: "Screen Sharing"; color: Design.ThemeTokens.text; font.pixelSize: 38 * unit; font.weight: Font.DemiBold }
    Rectangle {
        x: Design.ThemeTokens.safe * unit; y: 157 * unit; width: parent.width - 2 * x; height: 164 * unit
        radius: Design.ThemeTokens.radiusLarge * unit; color: Design.ThemeTokens.panel; border.color: Design.ThemeTokens.edge
        SystemIcon { x: 24 * unit; y: 30 * unit; width: 54 * unit; height: 54 * unit; symbol: "sharing" }
        Text { x: 96 * unit; y: 27 * unit; text: service.receiverName.replace("KiranLillyMinnu♡ ", ""); color: Design.ThemeTokens.text; font.pixelSize: 25 * unit; font.weight: Font.DemiBold }
        Text { x: 96 * unit; y: 65 * unit; text: "Desktop receiver simulation · no network discovery"; color: Design.ThemeTokens.muted; font.pixelSize: 14 * unit }
        Rectangle { x: 96 * unit; y: 106 * unit; width: 11 * unit; height: 11 * unit; radius: 6 * unit; color: service.discoverable ? "#9ad3c2" : "#c5a29b" }
        Text { x: 117 * unit; y: 100 * unit; text: service.state; color: Design.ThemeTokens.text; font.pixelSize: 17 * unit; font.weight: Font.Medium }
        Text { anchors.right: parent.right; anchors.rightMargin: 25 * unit; y: 104 * unit; text: service.deviceName ? (service.state === "Connected · demo" ? "Connected: " : "Request from: ") + service.deviceName : "No device connected"; color: Design.ThemeTokens.muted; font.pixelSize: 13 * unit }
    }
    Rectangle {
        x: Design.ThemeTokens.safe * unit; y: 340 * unit; width: 370 * unit; height: 329 * unit
        radius: Design.ThemeTokens.radiusMedium * unit; color: Design.ThemeTokens.panel; border.color: Design.ThemeTokens.edge
        Text { x: 20 * unit; y: 20 * unit; text: "PROTOCOL AVAILABILITY"; color: Design.ThemeTokens.accent; font.pixelSize: 11 * unit; font.letterSpacing: 2 * unit; font.weight: Font.DemiBold }
        Column {
            x: 20 * unit; y: 56 * unit; width: parent.width - 40 * unit; spacing: 17 * unit
            Repeater {
                model: [{title:"AirPlay", detail:"UxPlay integration pending"}, {title:"Miracast", detail:"Wi-Fi Direct unverified"}, {title:"DLNA", detail:"Receiver unavailable"}, {title:"Google Cast", detail:"Receiver unavailable"}]
                delegate: Row {
                    width: parent.width; height: 44 * unit; spacing: 12 * unit
                    SystemIcon { width: 28 * unit; height: 28 * unit; symbol: index === 0 ? "sharing" : index === 1 ? "display" : index === 2 ? "devices" : "wifi"; anchors.verticalCenter: parent.verticalCenter; opacity: 0.7 }
                    Column { anchors.verticalCenter: parent.verticalCenter; spacing: 3 * unit
                        Text { text: modelData.title; color: Design.ThemeTokens.text; font.pixelSize: 15 * unit; font.weight: Font.Medium }
                        Text { text: modelData.detail; color: Design.ThemeTokens.soft; font.pixelSize: 11 * unit }
                    }
                }
            }
        }
    }
    Column {
        x: 457 * unit; y: 340 * unit; width: parent.width - x - Design.ThemeTokens.safe * unit
        spacing: 5 * unit
        Repeater {
            model: [
                {title:"Discoverability", detail:service.discoverable ? "On · demo" : "Off", icon:"sharing"},
                {title:"Authorization", detail:"Always required", icon:"shield"},
                {title:"Simulate incoming device", detail:"Local test only", icon:"devices"},
                {title:"Approve request", detail:service.state === "Awaiting authorization · demo" ? "Pending" : "No request", icon:"check"},
                {title:"Reject or disconnect", detail:service.deviceName || "No device", icon:"power"},
                {title:"Pairing", detail:"No code in demo mode", icon:"remote"},
                {title:"Privacy", detail:"No network listener", icon:"shield"}
            ]
            delegate: FocusSurface {
                width: parent.width; height: 43 * unit; radius: Design.ThemeTokens.radiusSmall * unit
                focused: view.focusedIndex === index
                reducedMotion: view.reducedMotion; quality: view.quality
                SystemIcon { x: 11 * unit; anchors.verticalCenter: parent.verticalCenter; width: 23 * unit; height: 23 * unit; symbol: modelData.icon }
                Text { x: 44 * unit; anchors.verticalCenter: parent.verticalCenter; text: modelData.title; color: Design.ThemeTokens.text; font.pixelSize: 15 * unit }
                Text { anchors.right: parent.right; anchors.rightMargin: 13 * unit; anchors.verticalCenter: parent.verticalCenter; width: 175 * unit; horizontalAlignment: Text.AlignRight; text: modelData.detail; color: Design.ThemeTokens.muted; font.pixelSize: 12 * unit; elide: Text.ElideRight }
                MouseArea { anchors.fill: parent; onPressed: parent.pressed = true; onReleased: parent.pressed = false; onCanceled: parent.pressed = false; onClicked: view.activated(index) }
            }
        }
    }
    Text { visible: service.errorMessage !== ""; x: Design.ThemeTokens.safe * unit; y: 683 * unit; text: service.errorMessage; color: "#f2b2a9"; font.pixelSize: 13 * unit }
}
