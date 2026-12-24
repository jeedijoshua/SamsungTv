import QtQuick 2.15
import QtQuick.Window 2.15
import "components"

Window {
    id: root
    width: 1280; height: 720; minimumWidth: 960; minimumHeight: 540
    visible: true; title: "KantOS · Native TV frontend"
    color: "#0b141c"
    property real u: Math.min(width / 1280, height / 720)
    property string current: navigation.screen
    property var entries: entriesFor(current)
    property bool gridMode: current === "home" || current === "applications" || current === "inputs" || current === "media" || current === "power"
    property int columns: current === "home" ? 4 : (current === "inputs" || current === "power" ? 2 : 3)
    property string titleText: titleFor(current)
    property string descText: descriptionFor(current)

    function entriesFor(page) {
        switch (page) {
        case "home": return [
            {title:"Applications", subtitle:"Your space, your apps", symbol:"▦", route:"applications", accent:"#9bc6d1"},
            {title:"Live inputs", subtitle:"Choose a source", symbol:"▣", route:"inputs", accent:"#b9abdc"},
            {title:"Media", subtitle:"Browse your library", symbol:"▶", route:"media", accent:"#dbb58f"},
            {title:"Settings", subtitle:"Make it yours", symbol:"⚙", route:"settings", accent:"#9acdab"}
        ]
        case "applications": return [
            {title:"Media", subtitle:"Demo library", symbol:"▶", route:"media", accent:"#dbb58f"},
            {title:"Inputs", subtitle:"Demo sources", symbol:"▣", route:"inputs", accent:"#b9abdc"},
            {title:"Settings", subtitle:"Preferences", symbol:"⚙", route:"settings", accent:"#9acdab"},
            {title:"About KantOS", subtitle:"System details", symbol:"◇", route:"system", accent:"#9bc6d1"}
        ]
        case "inputs": return [
            {title:"TV", subtitle:"Demo source", symbol:"▣", action:"input", id:"TV", accent:"#9bc6d1"},
            {title:"HDMI 1", subtitle:"Demo source", symbol:"▣", action:"input", id:"HDMI 1", accent:"#b9abdc"},
            {title:"HDMI 2", subtitle:"Demo source", symbol:"▣", action:"input", id:"HDMI 2", accent:"#dbb58f"},
            {title:"AV", subtitle:"Demo source", symbol:"▣", action:"input", id:"AV", accent:"#9acdab"}
        ]
        case "media": return [
            {title:"Nature reel", subtitle:"Demo video", symbol:"▶", action:"media", id:"Nature reel", accent:"#9acdab"},
            {title:"City lights", subtitle:"Demo video", symbol:"▶", action:"media", id:"City lights", accent:"#dbb58f"},
            {title:"Family album", subtitle:"Demo photos", symbol:"▧", action:"media", id:"Family album", accent:"#b9abdc"}
        ]
        case "quickSettings": return [
            {title:"Sound", subtitle:"Adjust demo audio", symbol:"♪", route:"sound"},
            {title:"Picture", subtitle:"Choose a demo preset", symbol:"◐", route:"picture"},
            {title:"Network", subtitle:"Demo connectivity", symbol:"⌁", route:"network"},
            {title:"All settings", subtitle:"Browse all options", symbol:"⚙", route:"settings"}
        ]
        case "settings": return [
            {title:"Network", subtitle:"Connection preferences", symbol:"⌁", route:"network"},
            {title:"Display & picture", subtitle:"Picture presets", symbol:"◐", route:"picture"},
            {title:"Sound", subtitle:"Volume and mute", symbol:"♪", route:"sound"},
            {title:"Storage", subtitle:"Device capacity", symbol:"▤", route:"storage"},
            {title:"System information", subtitle:"Version and platform", symbol:"◇", route:"system"},
            {title:"Security & privacy", subtitle:"Privacy preferences", symbol:"◎", route:"security"},
            {title:"Power", subtitle:"Demo power actions", symbol:"⏻", route:"power"}
        ]
        case "network": return [
            {title:"Wi-Fi", subtitle:"Demo adapter preference", symbol:"⌁", action:"wifi", value:backend.wifiEnabled ? "On · demo" : "Off · demo"},
            {title:"Connection status", subtitle:"No live network scan", symbol:"◎", value:"Disconnected"},
            {title:"Network access", subtitle:"No listener or background service", symbol:"◇", value:"Disabled"}
        ]
        case "picture": return [
            {title:"Picture mode", subtitle:"Preview preference only", symbol:"◐", action:"picture", value:backend.pictureMode + " · demo"},
            {title:"Resolution", subtitle:"Target canvas", symbol:"▣", value:"1920 × 1080"},
            {title:"Hardware output", subtitle:"No display driver connected", symbol:"◇", value:"Unavailable"}
        ]
        case "sound": return [
            {title:"Volume", subtitle:"Use + / − to adjust", symbol:"♪", action:"volume", value:backend.volume + " · demo"},
            {title:"Mute", subtitle:"Use M to toggle", symbol:"◌", action:"mute", value:backend.muted ? "Muted · demo" : "On · demo"},
            {title:"Audio output", subtitle:"No device routing in Phase 1", symbol:"◇", value:"Unavailable"}
        ]
        case "storage": return [
            {title:"Capacity", subtitle:"No storage device queried", symbol:"▤", value:"Unavailable"},
            {title:"Media library", subtitle:"Sample items only", symbol:"▶", route:"media"},
            {title:"Application data", subtitle:"No persistent user data", symbol:"◇", value:"Demo"}
        ]
        case "system": return [
            {title:"Software", subtitle:"Native Qt frontend", symbol:"◇", value:"Phase 1 · 0.1.0"},
            {title:"Platform", subtitle:"Current development build", symbol:"▣", value:"macOS"},
            {title:"Target", subtitle:"Future embedded port", symbol:"◎", value:"ARMv7"},
            {title:"Hardware access", subtitle:"TV unmodified", symbol:"◌", value:"None"}
        ]
        case "security": return [
            {title:"Telemetry", subtitle:"Preference only; no collector exists", symbol:"◎", action:"telemetry", value:backend.telemetryEnabled ? "On · demo" : "Off · default"},
            {title:"App permissions", subtitle:"External apps cannot launch", symbol:"▦", value:"Restricted"},
            {title:"Updates", subtitle:"Signed updates planned", symbol:"◇", value:"Not available"}
        ]
        case "power": return [
            {title:"Sleep", subtitle:"Simulated action", symbol:"◌", action:"power", id:"Sleep", accent:"#9bc6d1"},
            {title:"Restart", subtitle:"Simulated action", symbol:"↻", action:"power", id:"Restart", accent:"#dbb58f"},
            {title:"Power off", subtitle:"Simulated action", symbol:"⏻", action:"power", id:"Power off", accent:"#e0a7a0"}
        ]
        default: return []
        }
    }
    function titleFor(page) {
        const titles = {home:"Good evening", applications:"Applications", inputs:"Choose an input", media:"Your media",
            quickSettings:"Quick settings", settings:"Settings", network:"Network", picture:"Display & picture",
            sound:"Sound", storage:"Storage", system:"System information", security:"Security & privacy", power:"Power"}
        return titles[page] || "KantOS"
    }
    function descriptionFor(page) {
        const descriptions = {home:"Everything in its place.", applications:"A quiet home for what you watch.",
            inputs:"Sources are simulated in this preview.", media:"A sample library to explore.",
            quickSettings:"The essentials, close at hand.", settings:"Tune your experience.",
            network:"Connectivity controls are simulated.", picture:"Find the look you love.",
            sound:"Clear, comfortable listening.", storage:"A view of device storage.",
            system:"Details about this preview.", security:"Privacy starts with clear choices.",
            power:"Power actions are simulated."}
        return descriptions[page] || ""
    }
    function activate(item) {
        if (!item) return
        if (item.route) { navigation.go(item.route); return }
        switch (item.action) {
        case "input": backend.selectInput(item.id); break
        case "media": backend.openMedia(item.id); break
        case "wifi": backend.toggleWifi(); break
        case "picture": backend.cyclePicture(); break
        case "volume": backend.volumeStep(5); break
        case "mute": backend.toggleMute(); break
        case "telemetry": backend.toggleTelemetry(); break
        case "power": backend.powerAction(item.id); break
        }
    }
    function handleAction(action) {
        if (action === "home") { navigation.home(); return }
        if (action === "mute") { backend.toggleMute(); return }
        if (action === "volumeUp") { backend.volumeStep(5); return }
        if (action === "volumeDown") { backend.volumeStep(-5); return }
        if (current === "boot") { if (action === "select" || action === "back") navigation.home(); return }
        if (action === "back") { navigation.back(); return }
        if (action === "select") { activate(entries[navigation.index]); return }
        if (action === "left" || action === "right" || action === "up" || action === "down")
            navigation.move(action, entries.length, gridMode ? columns : 1)
    }
    Connections { target: remote; function onAction(name) { root.handleAction(name) } }

    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#142a35" }
            GradientStop { position: 0.48; color: "#0d1b25" }
            GradientStop { position: 1.0; color: "#0a121a" }
        }
    }
    Rectangle {
        width: 700 * u; height: 700 * u; radius: width / 2
        x: root.width - 460 * u; y: -440 * u
        color: "#2e6468"; opacity: 0.11
    }

    Item {
        anchors.fill: parent; visible: current === "boot"
        Column {
            anchors.centerIn: parent; spacing: 20 * u
            Text { text: "K"; color: "#a9e1df"; font.pixelSize: 106 * u; font.weight: Font.Light; anchors.horizontalCenter: parent.horizontalCenter }
            Text { text: "K A N T O S"; color: "#f3f7f7"; font.pixelSize: 35 * u; font.letterSpacing: 8 * u; font.weight: Font.DemiBold; anchors.horizontalCenter: parent.horizontalCenter }
            Text { text: "A quieter way to watch"; color: "#b5c8cd"; font.pixelSize: 18 * u; anchors.horizontalCenter: parent.horizontalCenter }
            Text { text: "PHASE 1 · DESKTOP PREVIEW"; color: "#8fb7b8"; font.pixelSize: 12 * u; font.letterSpacing: 2 * u; anchors.horizontalCenter: parent.horizontalCenter }
        }
        Text { anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom; anchors.bottomMargin: 48 * u; text: "Press Enter to continue"; color: "#9eb9be"; font.pixelSize: 14 * u }
        MouseArea { anchors.fill: parent; onClicked: navigation.home() }
    }
    Timer { interval: 1800; running: current === "boot"; repeat: false; onTriggered: navigation.home() }

    Item {
        anchors.fill: parent; visible: current !== "boot"
        Rectangle { x: 0; y: 0; width: 158 * u; height: parent.height; color: "#0c1a22"; opacity: 0.72 }
        Column {
            x: 34 * u; y: 33 * u; spacing: 21 * u
            Text { text: "K"; color: "#b5e4e1"; font.pixelSize: 39 * u; font.weight: Font.Light; width: 82 * u; horizontalAlignment: Text.AlignHCenter }
            Repeater {
                model: [
                    {symbol:"⌂", label:"Home", route:"home"}, {symbol:"▦", label:"Apps", route:"applications"},
                    {symbol:"▣", label:"Inputs", route:"inputs"}, {symbol:"▶", label:"Media", route:"media"},
                    {symbol:"◐", label:"Quick", route:"quickSettings"}, {symbol:"⚙", label:"Settings", route:"settings"},
                    {symbol:"⏻", label:"Power", route:"power"}
                ]
                delegate: Item {
                    width: 82 * u; height: 62 * u
                    property bool active: current === modelData.route
                    Rectangle { anchors.fill: parent; radius: 12 * u; color: active ? "#24434a" : "transparent"; border.color: active ? "#6ca9a7" : "transparent" }
                    Column {
                        anchors.centerIn: parent; spacing: 1 * u
                        Text { text: modelData.symbol; color: active ? "#b8e6e2" : "#91a8b1"; font.pixelSize: 24 * u; font.family: "Arial"; anchors.horizontalCenter: parent.horizontalCenter }
                        Text { text: modelData.label; color: active ? "#ecf8f6" : "#90a5ae"; font.pixelSize: 11 * u; anchors.horizontalCenter: parent.horizontalCenter }
                    }
                    MouseArea { anchors.fill: parent; onClicked: modelData.route === "home" ? navigation.home() : navigation.go(modelData.route) }
                }
            }
        }

        Item {
            x: 206 * u; y: 37 * u; width: parent.width - x - 53 * u; height: parent.height - y
            Row {
                width: parent.width; height: 32 * u
                Text { text: "KANTOS"; color: "#b3d3d3"; font.pixelSize: 15 * u; font.letterSpacing: 3 * u; font.weight: Font.Bold }
                Item { width: parent.width - 390 * u; height: 1 }
                Text { text: "DESKTOP PREVIEW  •  DEMO SERVICES"; color: "#86a4ae"; font.pixelSize: 11 * u; font.letterSpacing: 1 * u }
            }
            Text { y: 76 * u; text: root.titleText; color: "#f7f9f9"; font.pixelSize: 46 * u; font.weight: Font.DemiBold }
            Text { y: 135 * u; text: root.descText; color: "#abc2ca"; font.pixelSize: 18 * u }

            Rectangle {
                visible: current === "home"
                y: 190 * u; width: parent.width; height: 168 * u; radius: 20 * u
                gradient: Gradient { GradientStop { position: 0; color: "#26464d" } GradientStop { position: 1; color: "#172d39" } }
                border.color: "#456068"
                Text { x: 28 * u; y: 25 * u; text: "THE VIEW AHEAD"; color: "#a8d9d4"; font.pixelSize: 12 * u; font.letterSpacing: 2 * u; font.weight: Font.Bold }
                Text { x: 28 * u; y: 59 * u; text: "A little more room to unwind."; color: "#f3f8f7"; font.pixelSize: 28 * u; font.weight: Font.DemiBold }
                Text { x: 28 * u; y: 111 * u; text: "Your apps, sources and settings in one calm place."; color: "#b8ccd0"; font.pixelSize: 15 * u }
                Text { anchors.right: parent.right; anchors.rightMargin: 45 * u; anchors.verticalCenter: parent.verticalCenter; text: "◯"; color: "#9fd4d0"; opacity: 0.4; font.pixelSize: 116 * u; font.weight: Font.Light }
            }
            Text {
                y: (current === "home" ? 379 : 205) * u
                text: current === "home" ? "EXPLORE" : (gridMode ? "EXPLORE" : "OPTIONS")
                color: "#8fb1b6"; font.pixelSize: 12 * u; font.letterSpacing: 2 * u; font.weight: Font.Bold
            }

            Grid {
                visible: root.gridMode
                y: (current === "home" ? 408 : 240) * u
                width: parent.width; columns: root.columns; spacing: 13 * u
                Repeater {
                    model: root.gridMode ? root.entries : []
                    delegate: FocusTile {
                        width: (parent.width - (root.columns - 1) * 13 * u) / root.columns
                        height: (current === "home" ? 153 : 170) * u
                        title: modelData.title; subtitle: modelData.subtitle; symbol: modelData.symbol
                        accent: modelData.accent || "#89c8ca"; selected: navigation.index === index
                        chosen: root.current === "inputs" && backend.input === modelData.id
                        onActivated: { navigation.setIndex(index, root.entries.length); root.activate(modelData) }
                    }
                }
            }
            Column {
                visible: !root.gridMode
                y: 240 * u; width: parent.width; spacing: 6 * u
                Repeater {
                    model: root.gridMode ? [] : root.entries
                    delegate: FocusRow {
                        width: parent.width; height: 52 * u
                        title: modelData.title; subtitle: modelData.subtitle; symbol: modelData.symbol
                        value: modelData.value || ""; selected: navigation.index === index
                        onActivated: { navigation.setIndex(index, root.entries.length); root.activate(modelData) }
                    }
                }
            }
        }
        Rectangle {
            x: 206 * u; anchors.bottom: parent.bottom; anchors.bottomMargin: 18 * u
            width: parent.width - x - 53 * u; height: 1; color: "#33515b"
        }
        Text {
            x: 206 * u; anchors.bottom: parent.bottom; anchors.bottomMargin: 24 * u
            text: "↑ ↓ ← →  Navigate     ENTER  Select     ESC  Back     HOME  Launcher     M  Mute     + / −  Volume"
            color: "#7697a0"; font.pixelSize: 11 * u
        }
    }
    Rectangle {
        visible: backend.message !== "" && current !== "boot"
        anchors.right: parent.right; anchors.rightMargin: 32 * u
        anchors.bottom: parent.bottom; anchors.bottomMargin: 55 * u
        width: Math.min(root.width * 0.6, messageText.implicitWidth + 48 * u)
        height: 56 * u; radius: 12 * u; color: "#2c454b"; border.color: "#73aaa9"
        Text { id: messageText; anchors.centerIn: parent; text: backend.message; color: "#eef9f7"; font.pixelSize: 14 * u; elide: Text.ElideRight; width: parent.width - 32 * u }
        MouseArea { anchors.fill: parent; onClicked: backend.clearMessage() }
    }
    Timer { interval: 4000; running: backend.message !== ""; repeat: false; onTriggered: backend.clearMessage() }
}
