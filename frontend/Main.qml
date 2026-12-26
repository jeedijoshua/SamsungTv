import QtQuick 2.15
import QtQuick.Window 2.15
import "components"
import "components" as Design

Window {
    id: root
    width: 1280; height: 720; minimumWidth: 960; minimumHeight: 540
    visible: true; title: "KiranLillyMinnu♡"; color: Design.ThemeTokens.ink
    property real u: Math.min(width / 1280, height / 720)
    property string page: navigation.screen
    property bool clockFocused: false
    property bool organizing: false
    property string lastLaunchedId: ""
    property string pendingPower: ""
    property int dialogChoice: 0
    property bool dialogOpen: pendingPower !== "" || sharing.state === "Awaiting authorization · demo"
    property bool dev: developmentMode
    property var rows: rowsFor(page)
    onPageChanged: { if (page !== "home" && page !== "applications") clockFocused = false; overlay.hide(); if (page === "controlCentre" || page === "quickSettings") overlay.show() }
    property var controlRows: [
        {title:"Wi-Fi", value:backend.wifiEnabled ? "On · demo" : "Off · demo", action:"wifi"},
        {title:"Ethernet", value:controls.ethernetStatus},
        {title:"Bluetooth", value:controls.bluetoothStatus},
        {title:"Volume", value:backend.volume + " · demo", action:"volume"},
        {title:"Mute", value:backend.muted ? "Muted · demo" : "On · demo", action:"mute"},
        {title:"Screen Sharing", value:sharing.state, route:"sharing"},
        {title:"Connected devices", value:controls.connectedDevices.indexOf("None") === 0 ? "None" : controls.connectedDevices},
        {title:"Display", value:"Demo", route:"picture"},
        {title:"HDMI inputs", value:backend.input + " · demo", route:"inputs"},
        {title:"Sleep timer", value:controls.sleepTimerStatus.indexOf("Unavailable") === 0 ? "Unavailable" : controls.sleepTimerStatus},
        {title:"Restart", value:"Simulated", action:"restart"},
        {title:"Shut down", value:"Simulated", action:"shutdown"}
    ]
    function rowsFor(screen) {
        switch (screen) {
        case "settings": return [
            {title:"Network", route:"network"}, {title:"Display & picture", route:"picture"},
            {title:"Sound", route:"sound"}, {title:"Storage", route:"storage"},
            {title:"System information", route:"system"}, {title:"Security & privacy", route:"security"},
            {title:"Remote & Devices", route:"remoteDevices"},
            {title:"Power", route:"power"}]
        case "remoteDevices": return [
            {title:"Phone remote", value:phonePairing.status},
            {title:"Connected device", value:phonePairing.connectedDevice},
            {title:"Pairing", value:"Unavailable · no QR code"},
            {title:"Pairing expiry", value:"No active pairing"},
            {title:"Disconnect & revoke", value:"Unavailable"},
            {title:"Connection", value:phonePairing.error}]
        case "environmentSchedule": return [
            {title:"Weather", route:"weather"},
            {title:"Morning starts", value:minuteText(environment.morningMinute), action:"morning"},
            {title:"Day starts", value:minuteText(environment.dayMinute), action:"day"},
            {title:"Evening starts", value:minuteText(environment.eveningMinute), action:"evening"},
            {title:"Night starts", value:minuteText(environment.nightMinute), action:"night"}]
        case "weather": return [
            {title:"Weather environment", value:weather.enabled ? "On" : "Off", action:"weatherToggle"},
            {title:"Latitude · Left/Right", value:weather.latitude.toFixed(1), action:"latitude"},
            {title:"Longitude · Left/Right", value:weather.longitude.toFixed(1), action:"longitude"},
            {title:"Status", value:weather.status},
            {title:"Provider", value:"Open-Meteo · CC BY 4.0"},
            {title:"Privacy", value:"Enabled: coordinates sent over HTTPS"}]
        case "network": return [
            {title:"Wi-Fi", value:backend.wifiEnabled ? "On · demo" : "Off · demo", action:"wifi"},
            {title:"Ethernet", value:controls.ethernetStatus}, {title:"Network scan", value:"Unsupported"}]
        case "picture": return [
            {title:"Picture mode", value:backend.pictureMode + " · demo", action:"picture"},
            {title:"Environment", value:environment.atmosphere, action:"environment"},
            {title:"Environment schedule", route:"environmentSchedule"},
            {title:"Performance profile", value:["Eco", "Balanced", "Premium"][preferences.graphicsQuality], action:"quality"},
            {title:"Animated wallpaper", value:preferences.animatedWallpaper ? "On" : "Off", action:"animated"},
            {title:"Display target", value:"1920 × 1080"}, {title:"Hardware output", value:"Unavailable"}]
        case "sound": return [
            {title:"Volume", value:backend.volume + " · demo", action:"volume"},
            {title:"Mute", value:backend.muted ? "On · demo" : "Off · demo", action:"mute"},
            {title:"Audio device", value:"Unavailable"}]
        case "storage": return [{title:"Capacity", value:"Unavailable · no storage adapter"}, {title:"Media library", route:"media"}]
        case "system": return [{title:"Software", value:"KiranLillyMinnu♡"}, {title:"Date & time", route:"dateTime"}, {title:"Platform", value:"macOS development"}, {title:"Target", value:"ARMv7 · untested"}]
        case "dateTime": return [
            {title:"Time format", value:["System locale", "12-hour", "24-hour"][preferences.timeFormat], action:"timeFormat"},
            {title:"Date format", value:["Weekday and month", "Locale short", "Locale long"][preferences.dateFormat], action:"dateFormat"},
            {title:"Timezone", value:clockService.timezoneText + " · system"}]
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
        if (screen === "weather") return "Weather"
        const names = {settings:"Settings", network:"Network", picture:"Display & picture", environmentSchedule:"Environment schedule", remoteDevices:"Remote & Devices", sound:"Sound", storage:"Storage", system:"System information", dateTime:"Date & time", security:"Security & privacy", power:"Power", inputs:"HDMI Inputs", media:"Media Player"}
        return names[screen] || "KiranLillyMinnu♡"
    }
    function minuteText(value) { return ("0" + Math.floor(value / 60)).slice(-2) + ":" + ("0" + value % 60).slice(-2) }
    function useRow(row) {
        if (!row) return
        if (row.route) { navigation.go(row.route); return }
        switch (row.action) {
        case "weatherToggle": weather.enabled = !weather.enabled; break
        case "latitude": weather.setLocation(weather.latitude + 0.1, weather.longitude); break
        case "longitude": weather.setLocation(weather.latitude, weather.longitude + 0.1); break
        case "wifi": backend.toggleWifi(); break
        case "volume": backend.volumeStep(5); break
        case "mute": backend.toggleMute(); break
        case "picture": backend.cyclePicture(); break
        case "animated": preferences.animatedWallpaper = !preferences.animatedWallpaper; break
        case "motion": preferences.reducedMotion = !preferences.reducedMotion; break
        case "environment": environment.selection = (environment.selection + 1) % 6; break
        case "morning": case "day": case "evening": case "night": environment.stepBoundary(row.action, 15); break
        case "wallpaper": preferences.wallpaper = (preferences.wallpaper + 1) % 2; break
        case "quality": preferences.graphicsQuality = (preferences.graphicsQuality + 1) % 3; break
        case "timeFormat": preferences.timeFormat = (preferences.timeFormat + 1) % 3; break
        case "dateFormat": preferences.dateFormat = (preferences.dateFormat + 1) % 3; break
        case "restart": pendingPower = "Restart"; dialogChoice = 0; break
        case "shutdown": pendingPower = "Power off"; dialogChoice = 0; break
        case "input": backend.selectInput(row.id); break
        case "media": backend.openMedia(row.title); break
        }
    }
    function activateApp(index) {
        if (index < 0 || index >= applications.applications.length) return
        openAppId(applications.applications[index].id)
    }
    function openAppId(id) {
        const route = applications.launch(id)
        if (!route) return
        const appList = applications.applications
        for (let i = 0; i < appList.length; ++i) {
            if (appList[i].id === id) { launchVeil.start(id, i, root.u); break }
        }
        lastLaunchedId = id
        navigation.go(route)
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
    function confirmDialog() {
        if (dialogChoice === 0) { cancelDialog(); return }
        if (pendingPower) { backend.powerAction(pendingPower); pendingPower = "" }
        else if (sharing.state === "Awaiting authorization · demo") sharing.authorize(true)
    }
    function cancelDialog() {
        if (pendingPower) pendingPower = ""
        else if (sharing.state === "Awaiting authorization · demo") sharing.authorize(false)
    }
    function handleAction(action) {
        if (action === "fullscreen") { if (root.visibility === Window.FullScreen) root.showNormal(); else root.showFullScreen(); return }
        if (dialogOpen) {
            if (action === "left") dialogChoice = 0
            else if (action === "right") dialogChoice = 1
            else if (action === "select") confirmDialog()
            else if (action === "back") cancelDialog()
            else if (action === "home") { clockFocused = false; cancelDialog(); overlay.hide(); navigation.home() }
            return
        }
        if (action === "control") { overlay.toggle(); return }
        if (action === "inputs") { clockFocused = false; overlay.hide(); navigation.go("inputs"); return }
        if (action === "home") { clockFocused = false; overlay.hide(); launchVeil.cancel(); lastLaunchedId = ""; organizing = false; navigation.home(); return }
        if (action === "mute") { backend.toggleMute(); return }
        if (action === "volumeUp") { backend.volumeStep(5); return }
        if (action === "volumeDown") { backend.volumeStep(-5); return }
        if (overlay.open) {
            if (action === "back") overlay.hide()
            else if (action === "select") useRow(controlRows[overlay.index])
            else if (action === "left" || action === "right") {
                if (overlay.index === 3) backend.volumeStep(action === "right" ? 5 : -5)
                else overlay.move(action === "right" ? 1 : -1, controlRows.length)
            } else if (action === "up" || action === "down") overlay.move(action === "down" ? 1 : -1, controlRows.length)
            return
        }
        if (clockFocused && !overlay.open) {
            if (action === "select") { overlay.show(); return }
            if (action === "down" || action === "back") { clockFocused = false; return }
            if (action === "left" || action === "right" || action === "up") return
        }
        if (action === "playPause" || action === "next" || action === "previous") { backend.playbackUnavailable(); return }
        if (action === "up" && (page === "home" || page === "applications") && navigation.index < 6) { clockFocused = true; return }
        if (page === "boot") { if (action === "select" || action === "back") navigation.home(); return }
        if (action === "back") {
            if (organizing) organizing = false
            else {
                launchVeil.cancel()
                navigation.back()
                if (page === "home" && lastLaunchedId) {
                    const appList = applications.applications
                    for (let i = 0; i < appList.length; ++i)
                        if (appList[i].id === lastLaunchedId) { launchVeil.reverse(lastLaunchedId, i, root.u); break }
                    lastLaunchedId = ""
                }
            }
            return
        }
        if (action === "organize" && page === "home") { organizing = !organizing; return }
        const isHome = page === "home" || page === "applications"
        if (page === "weather" && (action === "left" || action === "right")) {
            const delta = action === "right" ? 0.1 : -0.1
            if (navigation.index === 1) weather.setLocation(weather.latitude + delta, weather.longitude)
            if (navigation.index === 2) weather.setLocation(weather.latitude, weather.longitude + delta)
            return
        }
        const count = isHome ? applications.applications.length + applications.recent.length : (page === "sharing" ? 7 : rows.length)
        const columns = isHome ? 6 : 1
        if (action === "select") {
            if (isHome) {
                if (navigation.index < applications.applications.length) activateApp(navigation.index)
                else {
                    const recentApp = applications.recent[navigation.index - applications.applications.length]
                    if (recentApp) openAppId(recentApp.id)
                }
            }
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
    WallpaperSurface { suspended: root.visibility === Window.Minimized || root.visibility === Window.Hidden; variant: preferences.wallpaper; quality: preferences.graphicsQuality }
    Item {
        anchors.fill: parent; visible: page === "boot"
        Text { anchors.centerIn: parent; text: "KiranLillyMinnu♡"; color: Design.ThemeTokens.text; font.pixelSize: 47 * u; font.letterSpacing: 0; font.weight: Font.Light }
        Text { anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom; anchors.bottomMargin: 75 * u; text: "A more considered way to watch"; color: Design.ThemeTokens.muted; font.pixelSize: 14 * u }
        MouseArea { anchors.fill: parent; onClicked: navigation.home() }
    }
    Timer { interval: 15000; running: page === "boot"; repeat: false; onTriggered: navigation.home() }
    Item {
        anchors.fill: parent; visible: page !== "boot"
        Text { x: Design.ThemeTokens.safe * u; y: 31 * u; text: "KiranLillyMinnu♡"; color: Design.ThemeTokens.text; font.pixelSize: 17 * u; font.letterSpacing: 0; font.weight: Font.DemiBold }
        SystemIcon { anchors.right: clockHeader.left; anchors.rightMargin: 16 * u; y: 31 * u; width: 22 * u; height: 22 * u; symbol: "wifi"; opacity: backend.wifiEnabled ? 0.9 : 0.36 }
        ClockDateHeader {
            id: clockHeader
            anchors.right: parent.right; anchors.rightMargin: Design.ThemeTokens.safe * u; y: 18 * u
            unit: root.u; focused: root.clockFocused
            reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality
            timeText: clockService.timeText; dateText: clockService.dateText
            onActivated: { root.clockFocused = true; overlay.show() }
        }
        ScreenTransition {
            route: root.page; reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality
        Loader {
            anchors.fill: parent; active: page === "home" || page === "applications" || page === "controlCentre" || page === "quickSettings"
            sourceComponent: HomeView { unit: root.u; apps: applications.applications; recent: applications.recent; focusedIndex: root.clockFocused ? -1 : navigation.index; heroIndex: navigation.index; organizing: root.organizing; reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality; developmentMode: root.dev; onActivated: function(id) { root.openAppId(id) } }
        }
        Loader {
            anchors.fill: parent; active: page === "sharing"
            sourceComponent: SharingView { unit: root.u; focusedIndex: navigation.index; service: sharing; reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality; onActivated: function(index) { navigation.setIndex(index, 7); root.sharingAction(index) } }
        }
        Loader {
            anchors.fill: parent; active: page !== "home" && page !== "applications" && page !== "controlCentre" && page !== "quickSettings" && page !== "sharing" && page !== "boot"
            sourceComponent: SettingsView { unit: root.u; heading: root.heading(root.page); rows: root.rows; focusedIndex: navigation.index; reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality; onActivated: function(index) { navigation.setIndex(index, root.rows.length); root.useRow(root.rows[index]) } }
        }
        }
        Text { visible: root.dev; anchors.right: parent.right; anchors.rightMargin: Design.ThemeTokens.safe * u; anchors.bottom: parent.bottom; anchors.bottomMargin: 21 * u; text: "C  CONTROL CENTRE     ESC  BACK"; color: Design.ThemeTokens.soft; font.pixelSize: 11 * u }
    }
    ControlCentreOverlay {
        open: overlay.open; focusedIndex: overlay.index; values: root.controlRows; unit: root.u
        reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality
        onSelected: function(index) { overlay.select(index, root.controlRows.length); root.useRow(root.controlRows[index]) }
        onDismissed: overlay.hide()
    }
    LaunchVeil { id: launchVeil; reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality }
    NotificationOverlay { message: applications.message || backend.message; unit: root.u; reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality }
    SystemDialog {
        open: root.dialogOpen
        heading: root.pendingPower ? root.pendingPower + "?" : "Allow this device?"
        detail: root.pendingPower ? "This is a simulated power action. The computer will remain on." : "Demo device requests a local simulated connection. No network receiver is active."
        choice: root.dialogChoice; unit: root.u; reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality
        onAccepted: { root.dialogChoice = 1; root.confirmDialog() }
        onRejected: root.cancelDialog()
    }
    Timer { interval: 5000; running: !!(backend.message || applications.message); repeat: false; onTriggered: { backend.clearMessage(); applications.clearMessage() } }
}
