import QtQuick 2.15
import "." as Design

Item {
    id: header
    objectName: "clockDateHeader"
    property real unit: 1
    property bool focused: false
    property bool reducedMotion: false
    property int quality: 1
    property string timeText: ""
    property string dateText: ""
    property bool wifiEnabled: false
    signal activated()
    width: 270 * header.unit
    height: 72 * header.unit
    scale: focused ? 1.015 : 1
    Behavior on scale { NumberAnimation { duration: Design.MotionTokens.duration(Design.MotionTokens.focus, header.reducedMotion, header.quality); easing.type: Design.MotionTokens.easing } }
    Rectangle {
        anchors.fill: header
        radius: 14 * header.unit
        color: header.focused ? Design.ThemeTokens.rowFocused : "transparent"
        border.width: header.focused ? 1.5 * header.unit : 0
        border.color: Design.ThemeTokens.focus
        opacity: header.focused ? 1 : 0
        Behavior on opacity { NumberAnimation { duration: Design.MotionTokens.duration(Design.MotionTokens.focus, header.reducedMotion, header.quality) } }
    }
    Rectangle {
        x: 13 * header.unit; y: 2 * header.unit; width: header.width - 26 * header.unit; height: 1 * header.unit
        color: Design.ThemeTokens.accent; opacity: header.focused ? 0.55 : 0
        Behavior on opacity { NumberAnimation { duration: Design.MotionTokens.duration(Design.MotionTokens.focus, header.reducedMotion, header.quality) } }
    }
    SystemIcon { x: 16 * header.unit; y: 24 * header.unit; width: 21 * header.unit; height: 21 * header.unit; symbol: "wifi"; opacity: header.wifiEnabled ? 0.88 : 0.36 }
    Text {
        x: 44 * header.unit; y: 5 * header.unit; width: header.width - 56 * header.unit; height: 29 * header.unit
        text: header.timeText; color: Design.ThemeTokens.text
        horizontalAlignment: Text.AlignRight; verticalAlignment: Text.AlignVCenter
        font.pixelSize: 21 * header.unit; font.weight: Font.Medium
        font.features: ({"tnum": 1})
    }
    Text {
        x: 44 * header.unit; y: 34 * header.unit; width: header.width - 56 * header.unit; height: 32 * header.unit
        text: header.dateText; color: Design.ThemeTokens.muted
        horizontalAlignment: Text.AlignRight; verticalAlignment: Text.AlignTop
        font.pixelSize: 13 * header.unit; font.weight: Font.Normal
        wrapMode: Text.Wrap; maximumLineCount: 2; elide: Text.ElideLeft
    }
    MouseArea { anchors.fill: header; onClicked: header.activated() }
}
