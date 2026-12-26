import QtQuick 2.15
Item {
    id: atmosphere
    property bool running: false
    property bool rain: false
    property bool lightingPulse: true
    Rectangle {
        anchors.fill: parent
        color: "#e7c9a0"
        opacity: 0.015
        SequentialAnimation on opacity {
            running: atmosphere.running && atmosphere.lightingPulse; loops: Animation.Infinite
            NumberAnimation { to: 0.045; duration: 4200 }
            NumberAnimation { to: 0.015; duration: 4700 }
        }
    }
    Repeater {
        model: atmosphere.rain && atmosphere.running ? 24 : 0
        Rectangle {
            width: 1; height: 16; color: "#55d6e0ed"
            x: (index * 137 % 1000) / 1000 * atmosphere.width
            rotation: 12
            NumberAnimation on y {
                from: -20; to: atmosphere.height + 20
                duration: 1100 + (index % 5) * 170
                running: atmosphere.running; loops: Animation.Infinite
            }
        }
    }
}
