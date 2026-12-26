pragma Singleton
import QtQuick 2.15

QtObject {
    readonly property int press: 120
    readonly property int focus: 175
    readonly property int page: 250
    readonly property int panel: 300
    readonly property int panelClose: 220
    readonly property int notification: 200
    readonly property int launch: 310
    readonly property real focusScale: 1.05
    readonly property real pressScale: 0.975
    readonly property int easing: Easing.OutCubic
    function duration(base, reduced, quality) {
        if (reduced) return 0
        return quality === 0 ? Math.max(90, Math.round(base * 0.55)) : base
    }
}
