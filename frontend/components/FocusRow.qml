import QtQuick 2.15

Rectangle {
    id: row
    property string title: ""
    property string subtitle: ""
    property string symbol: "◇"
    property string value: ""
    property bool selected: false
    signal activated()
    radius: 14
    color: selected ? "#263942" : "#17232c"
    border.width: selected ? 2 : 1
    border.color: selected ? "#a9e1df" : "#31414a"
    Text { x: 20; anchors.verticalCenter: parent.verticalCenter; text: row.symbol; color: "#9ed7d5"; font.pixelSize: 27; font.family: "Arial" }
    Column {
        x: 68; anchors.verticalCenter: parent.verticalCenter; spacing: 3
        width: parent.width - 280
        Text { text: row.title; color: "#f6f8f9"; font.pixelSize: 20; font.weight: Font.DemiBold; width: parent.width; elide: Text.ElideRight }
        Text { text: row.subtitle; color: "#a5b7c0"; font.pixelSize: 13; width: parent.width; elide: Text.ElideRight }
    }
    Text {
        anchors.right: parent.right; anchors.rightMargin: 24; anchors.verticalCenter: parent.verticalCenter
        width: 165; horizontalAlignment: Text.AlignRight
        text: row.value === "" ? "›" : row.value
        color: selected ? "#bcebe7" : "#c2d0d5"; font.pixelSize: row.value === "" ? 30 : 15
        elide: Text.ElideRight
    }
    MouseArea { anchors.fill: parent; onClicked: row.activated() }
}
