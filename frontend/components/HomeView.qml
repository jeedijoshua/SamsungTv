import QtQuick 2.15
import "." as Design

Item {
    id: home
    objectName: "homeView"
    property real unit: 1
    property var apps: []
    property var recent: []
    property string focusZone: "dock"
    property int dockIndex: 0
    property int toolIndex: 0
    property int heroActionIndex: 0
    property bool showDetails: false
    property string inputName: ""
    property string sharingStatus: ""
    property bool reducedMotion: false
    property int quality: 1
    readonly property var dockIds: ["netflix", "youtube", "jiohotstar", "primevideo", "browser", "photos"]
    readonly property var selectedApp: dockIndex === 6 ? null : appForId(dockIds[dockIndex])
    readonly property var tools: [
        {title:"HDMI 1", subtitle:inputName === "HDMI 1" ? "Selected · demo" : "Unverified", icon:"inputs"},
        {title:"HDMI 2", subtitle:inputName === "HDMI 2" ? "Selected · demo" : "Unverified", icon:"inputs"},
        {title:"Live TV", subtitle:"Unavailable", icon:"livetv"},
        {title:"Media Player", subtitle:"Demo media", icon:"media"},
        {title:"Screen Mirroring", subtitle:sharingStatus, icon:"sharing"},
        {title:"Settings", subtitle:"System controls", icon:"settings"}
    ]
    signal activated(string id)
    signal appsActivated()
    signal toolActivated(int index)
    signal heroActionActivated(int index)
    anchors.fill: parent
    function appForId(id) {
        for (var i = 0; i < apps.length; ++i) if (apps[i].id === id) return apps[i]
        return null
    }
    function appName(app) { return app ? (app.id === "browser" ? "Web Browser" : app.name) : "All applications" }

    Rectangle {
        id: hero
        x: 54 * unit; y: 106 * unit; width: parent.width - 108 * unit; height: 232 * unit
        radius: 25 * unit; clip: true; color: Design.ThemeTokens.panelStrong
        border.width: 1; border.color: Design.ThemeTokens.edge
        Rectangle {
            anchors.fill: parent; radius: parent.radius
            gradient: Gradient {
                GradientStop { position: 0; color: "#46293b4b" }
                GradientStop { position: 1; color: "#12111b26" }
            }
        }
        Item {
            x: 30 * unit; y: 26 * unit; width: hero.width * 0.49 - 45 * unit; height: hero.height - 52 * unit
            Text { text: "SELECTED EXPERIENCE"; color: Design.ThemeTokens.accent; font.pixelSize: 11 * unit; font.weight: Font.DemiBold; font.letterSpacing: 1.2 * unit }
            Text {
                id: heroTitle
                y: 26 * unit; width: parent.width; height: 51 * unit
                text: home.appName(home.selectedApp); color: Design.ThemeTokens.text
                font.pixelSize: 34 * unit; font.weight: Font.DemiBold; elide: Text.ElideRight; verticalAlignment: Text.AlignVCenter
                onTextChanged: titleReveal.restart()
                NumberAnimation { id: titleReveal; target: heroTitle; property: "opacity"; from: 0.4; to: 1; duration: Design.MotionTokens.duration(220, home.reducedMotion, home.quality) }
            }
            Text {
                y: 83 * unit; width: parent.width; height: 43 * unit
                text: !home.selectedApp ? "Browse installed experiences" : home.showDetails ? home.selectedApp.requirements : (home.selectedApp.available ? "Built-in system experience" : home.selectedApp.compatibility)
                color: Design.ThemeTokens.muted; font.pixelSize: 14 * unit
                wrapMode: Text.WordWrap; maximumLineCount: 2; elide: Text.ElideRight
            }
            Row {
                y: 143 * unit; spacing: 10 * unit
                Repeater {
                    model: [!home.selectedApp ? "Browse Apps" : home.selectedApp.available ? "Open App" : "View Requirements", "Details"]
                    delegate: Rectangle {
                        width: index === 0 ? 150 * unit : 105 * unit; height: 36 * unit; radius: 12 * unit
                        color: home.focusZone === "hero" && home.heroActionIndex === index ? Design.ThemeTokens.rowFocused : Design.ThemeTokens.row
                        border.width: 1; border.color: home.focusZone === "hero" && home.heroActionIndex === index ? Design.ThemeTokens.focus : Design.ThemeTokens.edge
                        Text { anchors.centerIn: parent; text: modelData; color: Design.ThemeTokens.text; font.pixelSize: 12 * unit; font.weight: Font.Medium }
                        MouseArea { anchors.fill: parent; onClicked: home.heroActionActivated(index) }
                    }
                }
            }
        }
        Rectangle {
            x: hero.width * 0.51; y: 14 * unit; width: hero.width * 0.49 - 14 * unit; height: hero.height - 28 * unit
            radius: 18 * unit; clip: true; color: Design.ThemeTokens.row
            Image {
                id: heroArt
                anchors.fill: parent
                source: Design.IconRegistry.hero(home.selectedApp ? home.selectedApp.id : "apps")
                sourceSize.width: 768; sourceSize.height: 432
                fillMode: Image.PreserveAspectCrop; cache: true; asynchronous: true
                onSourceChanged: artReveal.restart()
                NumberAnimation { id: artReveal; target: heroArt; property: "opacity"; from: 0.35; to: 1; duration: Design.MotionTokens.duration(220, home.reducedMotion, home.quality) }
            }
            Rectangle {
                anchors.centerIn: parent; width: 150 * unit; height: width; radius: width / 2
                color: "#49303b59"; border.width: 1; border.color: "#65e7be91"
            }
            Image {
                anchors.centerIn: parent; width: 119 * unit; height: width
                source: Design.IconRegistry.application(home.selectedApp ? home.selectedApp.id : "apps")
                sourceSize.width: 256; sourceSize.height: 256
                fillMode: Image.PreserveAspectFit; asynchronous: true; cache: true
            }
            Rectangle { anchors.fill: parent; radius: parent.radius; color: "transparent"; border.width: 1; border.color: Design.ThemeTokens.edge }
        }
    }
    Text { x: 54 * unit; y: 353 * unit; text: "APPLICATIONS"; color: Design.ThemeTokens.muted; font.pixelSize: 11 * unit; font.weight: Font.DemiBold; font.letterSpacing: 1.4 * unit }
    Row {
        x: 54 * unit; y: 380 * unit; spacing: 12 * unit
        Repeater {
            model: 7
            delegate: Item {
                id: dockCard
                width: (1172 - 72) / 7 * unit; height: 159 * unit
                property bool current: home.focusZone === "dock" && home.dockIndex === index
                z: current ? 2 : 0; scale: current ? 1.04 : 1
                Behavior on scale { NumberAnimation { duration: Design.MotionTokens.duration(175, home.reducedMotion, home.quality); easing.type: Design.MotionTokens.easing } }
                Rectangle {
                    anchors.fill: parent; radius: 19 * unit
                    color: dockCard.current ? Design.ThemeTokens.rowFocused : Design.ThemeTokens.panel
                    border.width: 1; border.color: dockCard.current ? Design.ThemeTokens.focus : Design.ThemeTokens.edge
                }
                Rectangle {
                    x: (parent.width - width) / 2; y: 16 * unit; width: 82 * unit; height: width; radius: width / 2
                    color: dockCard.current ? Design.ThemeTokens.panelStrong : Design.ThemeTokens.row
                    clip: true
                    border.width: 1; border.color: dockCard.current ? "#75e7be91" : Design.ThemeTokens.edge
                    Image {
                        anchors.fill: parent; anchors.margins: 5 * unit
                        source: Design.IconRegistry.application(index === 6 ? "apps" : home.dockIds[index])
                        sourceSize.width: 160; sourceSize.height: 160
                        fillMode: Image.PreserveAspectFit; asynchronous: true; cache: true
                    }
                }
                Text {
                    x: 9 * unit; y: 112 * unit; width: parent.width - 18 * unit; height: 39 * unit
                    text: index === 6 ? "Apps" : home.appName(home.appForId(home.dockIds[index]))
                    color: Design.ThemeTokens.text; font.pixelSize: 14 * unit; font.weight: dockCard.current ? Font.DemiBold : Font.Medium
                    horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter
                    wrapMode: Text.WordWrap; maximumLineCount: 2; elide: Text.ElideRight
                }
                MouseArea { anchors.fill: parent; onClicked: { home.dockIndex = index; if (index === 6) home.appsActivated(); else home.activated(home.dockIds[index]) } }
            }
        }
    }
    Text { x: 54 * unit; y: 551 * unit; text: "INPUTS & QUICK TOOLS"; color: Design.ThemeTokens.muted; font.pixelSize: 11 * unit; font.weight: Font.DemiBold; font.letterSpacing: 1.4 * unit }
    Row {
        x: 54 * unit; y: 575 * unit; spacing: 10 * unit
        Repeater {
            model: home.tools
            delegate: Rectangle {
                id: toolCard
                width: (1172 - 50) / 6 * unit; height: 75 * unit; radius: 15 * unit
                property bool current: home.focusZone === "tools" && home.toolIndex === index
                color: current ? Design.ThemeTokens.rowFocused : Design.ThemeTokens.panel
                border.width: 1; border.color: current ? Design.ThemeTokens.focus : Design.ThemeTokens.edge
                Rectangle {
                    x: 10 * unit; y: 14 * unit; width: 44 * unit; height: width; radius: width / 2; color: Design.ThemeTokens.row
                    SystemIcon { anchors.centerIn: parent; width: 25 * unit; height: width; symbol: modelData.icon }
                }
                Text { x: 63 * unit; y: 13 * unit; width: parent.width - 70 * unit; text: modelData.title; color: Design.ThemeTokens.text; font.pixelSize: 13 * unit; font.weight: Font.Medium; elide: Text.ElideRight }
                Text { x: 63 * unit; y: 39 * unit; width: parent.width - 70 * unit; text: modelData.subtitle; color: Design.ThemeTokens.soft; font.pixelSize: 10 * unit; elide: Text.ElideRight }
                MouseArea { anchors.fill: parent; onClicked: home.toolActivated(index) }
            }
        }
    }
    Rectangle {
        x: 54 * unit; y: 671 * unit; width: parent.width - 108 * unit; height: 31 * unit; radius: 10 * unit
        color: Design.ThemeTokens.panel
        Text {
            x: 12 * unit; anchors.verticalCenter: parent.verticalCenter; width: parent.width * 0.55
            text: home.recent.length ? "RECENT  ·  " + home.recent.map(function(app) { return home.appName(app) }).join("  ·  ") : "RECENT  ·  Opened system apps appear here"
            color: Design.ThemeTokens.muted; font.pixelSize: 10 * unit; elide: Text.ElideRight
        }
        Text { anchors.right: parent.right; anchors.rightMargin: 12 * unit; anchors.verticalCenter: parent.verticalCenter; text: "OK  Select     Back  Return     Control Centre"; color: Design.ThemeTokens.muted; font.pixelSize: 10 * unit }
    }
}
