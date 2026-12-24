import QtQuick 2.15

Item {
    id: icon
    property var app
    property bool focused: false
    property bool reducedMotion: false
    signal activated()
    scale: focused ? 1.055 : 1
    Behavior on scale { NumberAnimation { duration: icon.reducedMotion ? 0 : 130; easing.type: Easing.OutCubic } }
    Rectangle {
        anchors.fill: parent; radius: 20
        color: icon.app ? icon.app.color : "#34505c"
        border.width: icon.focused ? 4 : 1
        border.color: icon.focused ? "#f4ffff" : "#6a7f88"
        Rectangle { anchors.fill: parent; anchors.margins: 5; radius: 16; color: "transparent"; border.color: "#46ffffff"; border.width: 1 }
        Text {
            anchors.centerIn: parent
            text: icon.app ? icon.app.monogram : ""
            color: "white"; font.family: "Arial"; font.weight: Font.Bold
            font.pixelSize: Math.min(parent.width * 0.34, 48)
        }
        Rectangle {
            visible: icon.app && !icon.app.available
            anchors.right: parent.right; anchors.rightMargin: 10
            anchors.top: parent.top; anchors.topMargin: 10
            width: 9; height: 9; radius: 5; color: "#f1c88b"
        }
    }
    MouseArea { anchors.fill: parent; onClicked: icon.activated() }
}
