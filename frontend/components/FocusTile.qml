import QtQuick 2.15

Rectangle {
    id: tile
    property string title: ""
    property string subtitle: ""
    property string symbol: "◇"
    property color accent: "#89c8ca"
    property bool selected: false
    property bool chosen: false
    signal activated()
    radius: 18
    color: selected ? "#24343d" : "#17232c"
    border.width: selected ? 3 : 1
    border.color: selected ? "#a9e1df" : "#32414b"
    clip: true

    Rectangle {
        width: parent.width * 0.8; height: parent.height * 0.8
        x: parent.width * 0.37; y: -parent.height * 0.33
        rotation: 29; radius: width / 2
        color: tile.accent; opacity: selected ? 0.17 : 0.10
    }
    Text {
        x: 22; y: 16; text: tile.symbol
        font.pixelSize: 33; font.family: "Arial"
        color: tile.accent
    }
    Text { visible: tile.chosen; anchors.right: parent.right; anchors.rightMargin: 18; y: 20; text: "SELECTED"; color: "#c7e9e4"; font.pixelSize: 11; font.letterSpacing: 1 }
    Column {
        x: 22; anchors.bottom: parent.bottom; anchors.bottomMargin: 22
        width: parent.width - 44; spacing: 5
        Text { text: tile.title; color: "#f5f7f8"; font.pixelSize: 22; font.weight: Font.DemiBold; elide: Text.ElideRight; width: parent.width }
        Text { text: tile.subtitle; color: "#adbdc6"; font.pixelSize: 14; elide: Text.ElideRight; width: parent.width }
    }
    MouseArea { anchors.fill: parent; onClicked: tile.activated() }
}
