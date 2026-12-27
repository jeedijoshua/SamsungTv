pragma Singleton
import QtQuick 2.15

QtObject {
    property string environmentMode: "Night"
    property bool reducedMotion: false
    property int graphicsQuality: 1
    readonly property color midnight: "#151C26"
    readonly property color twilight: "#586068"
    readonly property color lavender: "#54465F"
    readonly property color teal: "#395450"
    readonly property color gold: "#F3C995"
    readonly property color ivory: "#F7F4EF"
    readonly property color ink: midnight
    readonly property color text: ivory
    readonly property color muted: "#C9CDD3"
    readonly property color soft: "#AEB5BD"
    readonly property color accent: gold
    readonly property color focus: gold
    readonly property int environmentDensity: environmentMode === "Day" ? 4 : environmentMode === "Morning" ? 3 : environmentMode === "Rain" ? 3 : environmentMode === "Evening" ? 2 : 1
    readonly property bool brightEnvironment: environmentDensity >= 3
    property color panel: environmentDensity === 4 ? "#aa151c26" : environmentDensity === 3 ? "#a1151c26" : environmentDensity === 2 ? "#93151c26" : "#88151c26"
    property color panelStrong: environmentDensity === 4 ? "#d6151c26" : environmentDensity === 3 ? "#ce151c26" : environmentDensity === 2 ? "#c3151c26" : "#b9151c26"
    property color row: environmentDensity === 4 ? "#ae222830" : environmentDensity === 3 ? "#a5222830" : environmentDensity === 2 ? "#98222830" : "#8c222830"
    property color rowFocused: environmentDensity === 4 ? "#c34b4b48" : environmentDensity === 3 ? "#bc4b4b48" : environmentDensity === 2 ? "#b24b4b48" : "#a94b4b48"
    readonly property color glassTop: environmentDensity === 4 ? "#c143494d" : environmentDensity === 3 ? "#b743494d" : environmentDensity === 2 ? "#ae43494d" : "#a343494d"
    readonly property color glassMiddle: environmentDensity === 4 ? "#ba252b30" : environmentDensity === 3 ? "#af252b30" : environmentDensity === 2 ? "#a6252b30" : "#9b252b30"
    readonly property color glassBottom: environmentDensity === 4 ? "#b0151c26" : environmentDensity === 3 ? "#a5151c26" : environmentDensity === 2 ? "#9b151c26" : "#91151c26"
    readonly property color glassStrongTop: environmentDensity >= 3 ? "#d43d4347" : "#c43d4347"
    readonly property color glassStrongMiddle: environmentDensity >= 3 ? "#d0282e33" : "#c0282e33"
    readonly property color glassStrongBottom: environmentDensity >= 3 ? "#d1151c26" : "#c1151c26"
    readonly property color glassModalTop: "#e43d4347"
    readonly property color glassModalMiddle: "#e3293036"
    readonly property color glassModalBottom: "#e8151c26"
    readonly property color glassFocusTop: "#ca4b4b47"
    readonly property color glassFocusMiddle: "#ba303338"
    readonly property color glassFocusBottom: "#b51b222b"
    readonly property color edge: "#5cFFFFFF"
    readonly property color specular: "#78FFF0D9"
    readonly property color shadow: "#4a080D15"
    readonly property color scrim: "#ac080D15"
    Behavior on panel { ColorAnimation { duration: MotionTokens.duration(320, reducedMotion, graphicsQuality) } }
    Behavior on panelStrong { ColorAnimation { duration: MotionTokens.duration(320, reducedMotion, graphicsQuality) } }
    Behavior on row { ColorAnimation { duration: MotionTokens.duration(320, reducedMotion, graphicsQuality) } }
    Behavior on rowFocused { ColorAnimation { duration: MotionTokens.duration(320, reducedMotion, graphicsQuality) } }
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
