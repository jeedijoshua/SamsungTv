import QtQuick 2.15

Item {
    id: view
    property real unit: 1
    property string heading: "Settings"
    property var rows: []
    property int focusedIndex: 0
    signal activated(int index)
    anchors.fill: parent
    Text { x: 78 * unit; y: 130 * unit; text: view.heading; color: "#f5f8f9"; font.pixelSize: 37 * unit; font.weight: Font.DemiBold }
    Column {
        x: 78 * unit; y: 206 * unit; width: parent.width - 156 * unit; spacing: 8 * unit
        Repeater {
            model: view.rows
            delegate: Rectangle {
                width: parent.width; height: 54 * unit; radius: 11 * unit
                color: view.focusedIndex === index ? "#345367" : "#203441"
                border.width: view.focusedIndex === index ? 2 : 1
                border.color: view.focusedIndex === index ? "#e3f5f6" : "#415b66"
                Text { x: 18 * unit; anchors.verticalCenter: parent.verticalCenter; text: modelData.title; color: "#f6f9fa"; font.pixelSize: 18 * unit }
                Text { anchors.right: parent.right; anchors.rightMargin: 20 * unit; anchors.verticalCenter: parent.verticalCenter; text: modelData.value || "›"; color: "#b4c9d2"; font.pixelSize: 14 * unit }
                MouseArea { anchors.fill: parent; onClicked: view.activated(index) }
            }
        }
    }
}
