import QtQuick 2.15
import "." as Design

Item {
    id: library
    property real unit: 1
    property var apps: []
    property int focusedIndex: 0
    property bool streaming: false
    property bool reducedMotion: false
    property int quality: 1
    readonly property var shownApps: streaming ? orderedStreamingApps() : apps
    signal activated(string id)
    anchors.fill: parent
    function orderedStreamingApps() {
        var result = []
        var ids = ["netflix", "youtube", "jiohotstar", "primevideo", "browser", "photos"]
        for (var i = 0; i < ids.length; ++i)
            for (var j = 0; j < apps.length; ++j)
                if (apps[j].id === ids[i]) { result.push(apps[j]); break }
        return result
    }
    Text {
        x: Design.ThemeTokens.safe * unit; y: 108 * unit
        text: library.streaming ? "Streaming" : "All applications"
        color: Design.ThemeTokens.text; font.pixelSize: 32 * unit; font.weight: Font.DemiBold
    }
    Text {
        x: Design.ThemeTokens.safe * unit; y: 151 * unit
        text: library.streaming ? "Availability depends on compatible licensed runtimes" : "Installed experiences and system tools"
        color: Design.ThemeTokens.muted; font.pixelSize: 14 * unit
    }
    Grid {
        x: Design.ThemeTokens.safe * unit; y: 205 * unit
        width: parent.width - 2 * x; columns: 6; spacing: 13 * unit
        Repeater {
            model: library.shownApps
            delegate: ApplicationTile {
                width: (library.width - 2 * Design.ThemeTokens.safe * unit - 5 * 13 * unit) / 6
                unit: library.unit; app: modelData
                focused: library.focusedIndex === index
                reducedMotion: library.reducedMotion; quality: library.quality
                onActivated: library.activated(modelData.id)
            }
        }
    }
    Text {
        x: Design.ThemeTokens.safe * unit; y: 550 * unit; width: parent.width - 2 * x
        text: library.focusedIndex >= 0 && library.focusedIndex < library.shownApps.length ? (library.shownApps[library.focusedIndex].available ? "Built-in experience" : "Unavailable here · select to view requirements") : ""
        color: Design.ThemeTokens.muted; font.pixelSize: 13 * unit
    }
}
