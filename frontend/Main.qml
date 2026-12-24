import QtQuick 2.15
import QtQuick.Window 2.15
import "components"

Window {
    id: root
    width: 1280; height: 720; minimumWidth: 960; minimumHeight: 540
    visible: true; title: "KantOS"; color: "#071018"
    property real u: Math.min(width / 1280, height / 720)
    property string page: navigation.screen
    property bool organizing: false
    property bool dev: developmentMode
    property string clockText: Qt.formatTime(new Date(), "hh:mm")
    property var rows: rowsFor(page)
    property var controlRows: [
        {title:"Wi-Fi", value:backend.wifiEnabled ? "On · demo" : "Off · demo", action:"wifi"},
        {title:"Ethernet", value:controls.ethernetStatus},
        {title:"Bluetooth", value:controls.bluetoothStatus},
        {title:"Volume", value:backend.volume + " · demo", action:"volume"},
        {title:"Mute", value:backend.muted ? "Muted · demo" : "On · demo", action:"mute"},
        {title:"Screen Sharing", value:sharing.state, route:"sharing"},
        {title:"Connected devices", value:controls.connectedDevices},
        {title:"Display", value:"Picture controls · demo", route:"picture"},
        {title:"HDMI inputs", value:backend.input + " · demo", route:"inputs"},
        {title:"Sleep timer", value:controls.sleepTimerStatus},
        {title:"Restart", value:"Simulated", action:"restart"},
        {title:"Shut down", value:"Simulated", action:"shutdown"}
    ]
    Timer { interval: 30000; running: true; repeat: true; onTriggered: root.clockText = Qt.formatTime(new Date(), "hh:mm") }
    function rowsFor(screen) {
        switch (screen) {
        case "settings": return [
            {title:"Network", route:"network"}, {title:"Display & picture", route:"picture"},
            {title:"Sound", route:"sound"}, {title:"Storage", route:"storage"},
            {title:"System information", route:"system"}, {title:"Security & privacy", route:"security"},
            {title:"Power", route:"power"}]
        case "network": return [
            {title:"Wi-Fi", value:backend.wifiEnabled ? "On · demo" : "Off · demo", action:"wifi"},
            {title:"Ethernet", value:controls.ethernetStatus}, {title:"Network scan", value:"Unsupported"}]
        case "picture": return [
            {title:"Picture mode", value:backend.pictureMode + " · demo", action:"picture"},
            {title:"Display target", value:"1920 × 1080"}, {title:"Hardware output", value:"Unavailable"}]
        case "sound": return [
            {title:"Volume", value:backend.volume + " · demo", action:"volume"},
            {title:"Mute", value:backend.muted ? "On · demo" : "Off · demo", action:"mute"},
            {title:"Audio device", value:"Unavailable"}]
        case "storage": return [{title:"Capacity", value:"Unavailable · no storage adapter"}, {title:"Media library", route:"media"}]
        case "system": return [{title:"Software", value:"KantOS Phase 2"}, {title:"Platform", value:"macOS development"}, {title:"Target", value:"ARMv7 · untested"}]
        case "security": return [
            {title:"Telemetry", value:"Off · no collector"},
            {title:"Reduced motion", value:preferences.reducedMotion ? "On" : "Off", action:"motion"},
            {title:"Screen sharing privacy", route:"sharing"},
            {title:"Application isolation", value:"Required for external apps"}]
        case "power": return [{title:"Sleep timer", value:controls.sleepTimerStatus}, {title:"Restart", value:"Simulated", action:"restart"}, {title:"Shut down", value:"Simulated", action:"shutdown"}]
        case "inputs": return [{title:"TV", value:backend.input === "TV" ? "Selected · demo" : "Demo", action:"input", id:"TV"},
            {title:"HDMI 1", value:backend.input === "HDMI 1" ? "Selected · demo" : "Demo", action:"input", id:"HDMI 1"},
            {title:"HDMI 2", value:backend.input === "HDMI 2" ? "Selected · demo" : "Demo", action:"input", id:"HDMI 2"},
            {title:"AV", value:backend.input === "AV" ? "Selected · demo" : "Demo", action:"input", id:"AV"}]
        case "media": return [{title:"Nature reel", value:"Demo item", action:"media"}, {title:"City lights", value:"Demo item", action:"media"}, {title:"Family album", value:"Demo item", action:"media"}]
        default: return []
        }
    }
    function heading(screen) {
        const names = {settings:"Settings", network:"Network", picture:"Display & picture", sound:"Sound", storage:"Storage", system:"System information", security:"Security & privacy", power:"Power", inputs:"HDMI Inputs", media:"Media Player"}
        return names[screen] || "KantOS"
    }
    function useRow(row) {
        if (!row) return
        if (row.route) { navigation.go(row.route); return }
        switch (row.action) {
        case "wifi": backend.toggleWifi(); break
        case "volume": backend.volumeStep(5); break
        case "mute": backend.toggleMute(); break
        case "picture": backend.cyclePicture(); break
        case "motion": preferences.reducedMotion = !preferences.reducedMotion; break
        case "restart": backend.powerAction("Restart"); break
        case "shutdown": backend.powerAction("Power off"); break
        case "input": backend.selectInput(row.id); break
        case "media": backend.openMedia(row.title); break
        }
    }
    function activateApp(index) {
        if (index < 0 || index >= applications.applications.length) return
        const route = applications.launch(applications.applications[index].id)
        if (route) navigation.go(route)
    }
    function sharingAction(index) {
        switch (index) {
        case 0: sharing.discoverable ? sharing.disable() : sharing.enableDemo(); break
        case 1: break
        case 2: sharing.requestConnection("Demo device"); break
        case 3: sharing.authorize(true); break
        case 4: if (!sharing.authorize(false)) sharing.disconnect(); break
        }
    }
    function handleAction(action) {
        if (action === "fullscreen") { if (root.visibility === Window.FullScreen) root.showNormal(); else root.showFullScreen(); return }
        if (action === "control") { if (page === "controlCentre" || page === "quickSettings") navigation.back(); else navigation.go("controlCentre"); return }
        if (action === "home") { organizing = false; navigation.home(); return }
        if (action === "mute") { backend.toggleMute(); return }
        if (action === "volumeUp") { backend.volumeStep(5); return }
        if (action === "volumeDown") { backend.volumeStep(-5); return }
        if (page === "boot") { if (action === "select" || action === "back") navigation.home(); return }
        if (action === "back") { if (organizing) organizing = false; else navigation.back(); return }
        if (action === "organize" && page === "home") { organizing = !organizing; return }
        const isHome = page === "home" || page === "applications"
        const isCentre = page === "controlCentre" || page === "quickSettings"
        const count = isHome ? applications.applications.length + applications.recent.length : (isCentre ? controlRows.length : (page === "sharing" ? 7 : rows.length))
        const columns = isHome ? 6 : (isCentre ? 3 : 1)
        if (action === "select") {
            if (isHome) {
                if (navigation.index < applications.applications.length) activateApp(navigation.index)
                else {
                    const recentApp = applications.recent[navigation.index - applications.applications.length]
                    if (recentApp) { const route = applications.launch(recentApp.id); if (route) navigation.go(route) }
                }
            }
            else if (isCentre) useRow(controlRows[navigation.index])
            else if (page === "sharing") sharingAction(navigation.index)
            else useRow(rows[navigation.index])
            return
        }
        if (action === "left" || action === "right" || action === "up" || action === "down") {
            if (organizing && isHome && navigation.index < applications.applications.length) {
                const offset = action === "left" ? -1 : action === "right" ? 1 : action === "up" ? -6 : 6
                if (applications.move(applications.applications[navigation.index].id, offset))
                    navigation.setIndex(navigation.index + offset, count)
            } else navigation.move(action, count, columns)
        }
    }
    Connections { target: remote; function onAction(name) { root.handleAction(name) } }
    Rectangle { anchors.fill: parent; gradient: Gradient { GradientStop { position: 0; color: "#1c374b" } GradientStop { position: 0.5; color: "#0f2332" } GradientStop { position: 1; color: "#071018" } } }
    Rectangle { width: 820 * u; height: 520 * u; radius: width / 2; x: root.width - 390 * u; y: -340 * u; color: "#32637a"; opacity: 0.17 }
    Rectangle { width: 750 * u; height: 300 * u; radius: width / 2; x: -350 * u; y: root.height - 150 * u; color: "#45637e"; opacity: 0.08 }
    Item {
        anchors.fill: parent; visible: page === "boot"
        Text { anchors.centerIn: parent; text: "KANTOS"; color: "#f1f8fa"; font.pixelSize: 50 * u; font.letterSpacing: 10 * u; font.weight: Font.Light }
        Text { anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom; anchors.bottomMargin: 75 * u; text: "Native television shell · desktop development"; color: "#a6bdc7"; font.pixelSize: 14 * u }
        MouseArea { anchors.fill: parent; onClicked: navigation.home() }
    }
    Timer { interval: 900; running: page === "boot"; repeat: false; onTriggered: navigation.home() }
    Item {
        anchors.fill: parent; visible: page !== "boot"
        Text { x: 78 * u; y: 40 * u; text: "KANTOS"; color: "#eef7f9"; font.pixelSize: 19 * u; font.letterSpacing: 4 * u; font.weight: Font.DemiBold }
        Text { anchors.right: parent.right; anchors.rightMargin: 78 * u; y: 40 * u; text: root.clockText; color: "#e8f3f6"; font.pixelSize: 21 * u; font.weight: Font.Medium }
        Rectangle { x: 78 * u; y: 84 * u; width: parent.width - 156 * u; height: 1; color: "#567181"; opacity: 0.45 }
        Loader {
            anchors.fill: parent; active: page === "home" || page === "applications"
            sourceComponent: HomeView { unit: root.u; apps: applications.applications; recent: applications.recent; focusedIndex: navigation.index; organizing: root.organizing; reducedMotion: preferences.reducedMotion; developmentMode: root.dev; onActivated: function(id) { const route = applications.launch(id); if (route) navigation.go(route) } }
        }
        Loader {
            anchors.fill: parent; active: page === "controlCentre" || page === "quickSettings"
            sourceComponent: ControlCentre { unit: root.u; focusedIndex: navigation.index; rows: root.controlRows; onActivated: function(index) { navigation.setIndex(index, root.controlRows.length); root.useRow(root.controlRows[index]) } }
        }
        Loader {
            anchors.fill: parent; active: page === "sharing"
            sourceComponent: SharingView { unit: root.u; focusedIndex: navigation.index; service: sharing; onActivated: function(index) { navigation.setIndex(index, 7); root.sharingAction(index) } }
        }
        Loader {
            anchors.fill: parent; active: page !== "home" && page !== "applications" && page !== "controlCentre" && page !== "quickSettings" && page !== "sharing" && page !== "boot"
            sourceComponent: SettingsView { unit: root.u; heading: root.heading(root.page); rows: root.rows; focusedIndex: navigation.index; onActivated: function(index) { navigation.setIndex(index, root.rows.length); root.useRow(root.rows[index]) } }
        }
        Text { visible: root.dev; anchors.right: parent.right; anchors.rightMargin: 78 * u; anchors.bottom: parent.bottom; anchors.bottomMargin: 28 * u; text: page === "home" ? "C  CONTROL CENTRE" : "ESC  BACK      C  CONTROL CENTRE"; color: "#91aeba"; font.pixelSize: 12 * u; font.letterSpacing: 1 * u }
    }
    Rectangle {
        visible: (backend.message || applications.message) && page !== "boot"
        anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom; anchors.bottomMargin: 58 * u
        width: Math.min(root.width - 100 * u, 660 * u); height: 52 * u; radius: 12 * u; color: "#2a4757"; border.color: "#9acbd2"
        Text { anchors.centerIn: parent; width: parent.width - 28 * u; text: applications.message || backend.message; color: "#f4fafb"; font.pixelSize: 14 * u; elide: Text.ElideRight; horizontalAlignment: Text.AlignHCenter }
        MouseArea { anchors.fill: parent; onClicked: { backend.clearMessage(); applications.clearMessage() } }
    }
    Timer { interval: 5000; running: !!(backend.message || applications.message); repeat: false; onTriggered: { backend.clearMessage(); applications.clearMessage() } }
}
