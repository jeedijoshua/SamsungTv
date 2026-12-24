pragma Singleton
import QtQuick 2.15

QtObject {
    readonly property color ink: "#080c16"
    readonly property color text: "#f6f4f2"
    readonly property color muted: "#c8cbd4"
    readonly property color soft: "#969ca9"
    readonly property color accent: "#e7c6ae"
    readonly property color focus: "#fff7ef"
    readonly property color panel: "#e91b2232"
    readonly property color panelStrong: "#f21b2030"
    readonly property color row: "#b02e3444"
    readonly property color rowFocused: "#d0585360"
    readonly property int safe: 70
    readonly property int space1: 6
    readonly property int space2: 12
    readonly property int space3: 20
    readonly property int space4: 32
    readonly property int space5: 48
    readonly property int radiusSmall: 12
    readonly property int radiusMedium: 20
    readonly property int radiusLarge: 30
    readonly property int iconSmall: 24
    readonly property int iconMedium: 36
    readonly property int tileWidth: 174
    readonly property int tileHeight: 94
    readonly property int typeCaption: 13
    readonly property int typeBody: 17
    readonly property int typeTitle: 24
    readonly property int typeDisplay: 40
    readonly property string fontFamily: Qt.application.font.family
}
