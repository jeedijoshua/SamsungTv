pragma Singleton
import QtQuick 2.15

QtObject {
    property string environmentMode: "Night"
    readonly property color midnight: "#171C30"
    readonly property color twilight: "#303B59"
    readonly property color lavender: "#54465F"
    readonly property color teal: "#395450"
    readonly property color gold: "#E7BE91"
    readonly property color ivory: "#F2EDE7"
    readonly property color ink: midnight
    readonly property color text: ivory
    readonly property color muted: "#D7D1CD"
    readonly property color soft: "#B6AFB4"
    readonly property color accent: gold
    readonly property color focus: gold
    property color panel: environmentMode === "Morning" ? "#bb395450" : environmentMode === "Day" ? "#b4303b59" : environmentMode === "Evening" ? "#c254465f" : environmentMode === "Rain" ? "#d0303b59" : "#d0171c30"
    property color panelStrong: environmentMode === "Morning" ? "#df303b59" : environmentMode === "Day" ? "#d5303b59" : environmentMode === "Evening" ? "#e044354f" : environmentMode === "Rain" ? "#e5263049" : "#e5171c30"
    property color row: environmentMode === "Morning" ? "#98415a56" : environmentMode === "Day" ? "#943b5062" : environmentMode === "Evening" ? "#9c54465f" : environmentMode === "Rain" ? "#a339485c" : "#98303b59"
    property color rowFocused: environmentMode === "Morning" ? "#c35e7168" : environmentMode === "Day" ? "#c0576879" : environmentMode === "Evening" ? "#c16c5b70" : environmentMode === "Rain" ? "#c2536474" : "#bf54465f"
    readonly property color edge: "#857d8996"
    readonly property color scrim: "#a6171c30"
    Behavior on panel { ColorAnimation { duration: 2300 } }
    Behavior on panelStrong { ColorAnimation { duration: 2300 } }
    Behavior on row { ColorAnimation { duration: 2300 } }
    Behavior on rowFocused { ColorAnimation { duration: 2300 } }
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
