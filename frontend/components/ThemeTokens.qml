pragma Singleton
import QtQuick 2.15

QtObject {
    property string environmentMode: "Night"
    readonly property color midnight: "#101820"
    readonly property color twilight: "#586068"
    readonly property color lavender: "#54465F"
    readonly property color teal: "#395450"
    readonly property color gold: "#F2C58F"
    readonly property color ivory: "#F5F3EF"
    readonly property color ink: midnight
    readonly property color text: ivory
    readonly property color muted: "#C4C9CF"
    readonly property color soft: "#AEB5BD"
    readonly property color accent: gold
    readonly property color focus: gold
    readonly property bool brightEnvironment: environmentMode === "Morning" || environmentMode === "Day"
    property color panel: brightEnvironment ? "#a6101820" : "#89101820"
    property color panelStrong: brightEnvironment ? "#d4101820" : "#ba101820"
    property color row: brightEnvironment ? "#ac25292d" : "#8e25292d"
    property color rowFocused: brightEnvironment ? "#cb4d4d48" : "#b44d4d48"
    readonly property color glassTop: brightEnvironment ? "#bc45494a" : "#a545494a"
    readonly property color glassMiddle: brightEnvironment ? "#b3262a2d" : "#a0262a2d"
    readonly property color glassBottom: brightEnvironment ? "#a9171d20" : "#94171d20"
    readonly property color glassStrongTop: brightEnvironment ? "#d63c4042" : "#c53c4042"
    readonly property color glassStrongMiddle: brightEnvironment ? "#d225292d" : "#c325292d"
    readonly property color glassStrongBottom: brightEnvironment ? "#d8171c20" : "#c8171c20"
    readonly property color glassModalTop: "#e43c4042"
    readonly property color glassModalMiddle: "#e325292d"
    readonly property color glassModalBottom: "#e8171c20"
    readonly property color glassFocusTop: "#d05c5850"
    readonly property color glassFocusMiddle: "#bd41423f"
    readonly property color glassFocusBottom: "#b925292a"
    readonly property color edge: "#5cFFFFFF"
    readonly property color specular: "#78FFF4E4"
    readonly property color shadow: "#4a000000"
    readonly property color scrim: "#ac080c11"
    Behavior on panel { ColorAnimation { duration: 320 } }
    Behavior on panelStrong { ColorAnimation { duration: 320 } }
    Behavior on row { ColorAnimation { duration: 320 } }
    Behavior on rowFocused { ColorAnimation { duration: 320 } }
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
}
