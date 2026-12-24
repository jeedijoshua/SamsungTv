import QtQuick 2.15

Item {
    id: view
    property real unit: 1
    property int focusedIndex: 0
    property var service
    signal activated(int index)
    anchors.fill: parent
    Text { x: 78 * unit; y: 130 * unit; text: "Screen Sharing"; color: "#f6f9fa"; font.pixelSize: 37 * unit; font.weight: Font.DemiBold }
    Text { x: 78 * unit; y: 185 * unit; text: "AirPlay, Miracast, DLNA and Cast receivers are unavailable on this build."; color: "#b9c9cf"; font.pixelSize: 15 * unit }
    Rectangle {
        x: 78 * unit; y: 235 * unit; width: parent.width - 156 * unit; height: 108 * unit
        radius: 16 * unit; color: "#1f3845"; border.color: "#466271"
        Text { x: 22 * unit; y: 19 * unit; text: service.receiverName; color: "#eff8fa"; font.pixelSize: 22 * unit; font.weight: Font.DemiBold }
        Text { x: 22 * unit; y: 59 * unit; text: "State: " + service.state + "    ·    Device: " + (service.deviceName || "none"); color: "#b8ced5"; font.pixelSize: 14 * unit }
    }
    Column {
        x: 78 * unit; y: 350 * unit; width: parent.width - 156 * unit; spacing: 6 * unit
        Repeater {
            model: [
                {title:"Demo discoverability", value: service.discoverable ? "On · local simulation" : "Off"},
                {title:"Connection authorization", value:"Required"},
                {title:"Simulate incoming device", value:"Tests authorization flow without a listener"},
                {title:"Approve request", value: service.state === "Awaiting authorization · demo" ? "Pending" : "No request"},
                {title:"Reject or disconnect", value:"End current demo session"},
                {title:"Pairing", value:"No code or credential · demo only"},
                {title:"Protocols", value:"AirPlay · Miracast · DLNA · Cast unavailable"}
            ]
            delegate: Rectangle {
                width: parent.width; height: 38 * unit; radius: 9 * unit
                color: view.focusedIndex === index ? "#365569" : "#1c303d"
                border.color: view.focusedIndex === index ? "#d2eff0" : "#3b5561"
                border.width: view.focusedIndex === index ? 2 : 1
                Text { x: 15 * unit; anchors.verticalCenter: parent.verticalCenter; text: modelData.title; color: "#f4f8f9"; font.pixelSize: 16 * unit }
                Text { anchors.right: parent.right; anchors.rightMargin: 16 * unit; anchors.verticalCenter: parent.verticalCenter; text: modelData.value; color: "#b5cbd2"; font.pixelSize: 12 * unit }
                MouseArea { anchors.fill: parent; onClicked: view.activated(index) }
            }
        }
    }
    Text { x: 78 * unit; y: 665 * unit; text: service.errorMessage || "Desktop simulation only · no sender can discover this receiver"; color: "#b9c7cb"; font.pixelSize: 13 * unit }
}
