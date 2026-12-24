import QtQuick 2.15

Item {
    id: centre
    property real unit: 1
    property int focusedIndex: 0
    property var rows: []
    signal activated(int index)
    anchors.fill: parent
    Text { x: 78 * unit; y: 136 * unit; text: "Control Centre"; color: "#f5f8fa"; font.pixelSize: 37 * unit; font.weight: Font.DemiBold }
    Text { x: 78 * unit; y: 187 * unit; text: "Quick access to system controls"; color: "#a9bec7"; font.pixelSize: 16 * unit }
    Grid {
        x: 78 * unit; y: 242 * unit; width: parent.width - 156 * unit; columns: 3; spacing: 12 * unit
        Repeater {
            model: centre.rows
            delegate: Rectangle {
                width: (centre.width - 156 * unit - 24 * unit) / 3; height: 93 * unit
                radius: 15 * unit; color: centre.focusedIndex === index ? "#345365" : "#213643"
                border.width: centre.focusedIndex === index ? 3 : 1; border.color: centre.focusedIndex === index ? "#d6f3f3" : "#425b66"
                Text { x: 18 * unit; y: 18 * unit; text: modelData.title; color: "#f4f7f8"; font.pixelSize: 18 * unit; font.weight: Font.DemiBold }
                Text { x: 18 * unit; y: 51 * unit; width: parent.width - 36 * unit; text: modelData.value; color: "#adc5cf"; font.pixelSize: 12 * unit; elide: Text.ElideRight }
                MouseArea { anchors.fill: parent; onClicked: centre.activated(index) }
            }
        }
    }
}
