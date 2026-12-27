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
    property string homeZone: "dock"
    property string headerZone: "content"
    property int dockIndex: 0
    property int toolIndex: 0
    property int heroActionIndex: 0
    property bool heroDetails: false
    onDockIndexChanged: heroDetails = false
    property int tabIndex: 0
    property bool organizing: false
    property string lastLaunchedId: ""
    property int filePage: 0
    property bool mediaFullscreen: false
    property string pendingPower: ""
    property int dialogChoice: 0
    property bool dialogOpen: pendingPower !== "" || sharing.state === "Awaiting authorization · demo"
    property bool dev: developmentMode
    Binding { target: Design.ThemeTokens; property: "environmentMode"; value: environment.atmosphere }
    Binding { target: Design.ThemeTokens; property: "reducedMotion"; value: preferences.reducedMotion }
    Binding { target: Design.ThemeTokens; property: "graphicsQuality"; value: preferences.graphicsQuality }
    property var rows: rowsFor(page)
    function tabFor(screen) {
        if (screen === "home" || screen === "applications" || screen === "controlCentre" || screen === "quickSettings") return 0
        if (screen === "streaming") return 1
        if (screen === "inputs" || screen === "sharing") return 2
        if (screen === "media" || screen === "files") return 3
        return 4
    }
    onPageChanged: {
        if (page !== "media" && mediaFullscreen) mediaFullscreen = false
        if (page !== "media" && mediaService.kind !== "") mediaService.stop()
        clockFocused = false
        tabIndex = tabFor(page)
        if (page !== "home") headerZone = "content"
        overlay.hide()
        if (page === "controlCentre" || page === "quickSettings") overlay.show()
    }
    property var controlRows: [
        {title:"Wi-Fi", value:root.dev ? (backend.wifiEnabled ? "On · demo" : "Off · demo") : networkService.wifiState, action:root.dev ? "wifi" : ""},
        {title:"Ethernet", value:networkService.statusText},
        {title:"Bluetooth", value:controls.bluetoothStatus},
        {title:"Volume", value:backend.audioControlAvailable ? backend.volume + (root.dev ? " · demo" : "") : "System audio unavailable", action:backend.audioControlAvailable ? "volume" : ""},
        {title:"Mute", value:backend.muteControlAvailable ? (backend.muted ? "Muted" : "On") + (root.dev ? " · demo" : "") : "Unavailable", action:backend.muteControlAvailable ? "mute" : ""},
        {title:"Screen Sharing", value:sharing.state, route:"sharing"},
        {title:"Connected devices", value:controls.connectedDevices.indexOf("None") === 0 ? "None" : controls.connectedDevices},
        {title:"Display", value:"Demo", route:"picture"},
        {title:"HDMI inputs", value:root.dev ? backend.input + " · demo" : "Hardware unverified", route:"inputs"},
        {title:"Sleep timer", value:controls.sleepTimerStatus.indexOf("Unavailable") === 0 ? "Unavailable" : controls.sleepTimerStatus},
        {title:"Restart", value:root.dev ? "Simulated" : "Unavailable", action:"restart"},
        {title:"Shut down", value:root.dev ? "Simulated" : "Unavailable", action:"shutdown"}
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
            {title:"Local connection", value:networkService.statusText},
            {title:"IPv4", value:networkService.ipv4Addresses.length ? networkService.ipv4Addresses[0] : "None"},
            {title:"IPv6", value:networkService.ipv6Addresses.length ? networkService.ipv6Addresses[0] : "None"},
            {title:"Wi-Fi", value:networkService.wifiState},
            {title:"Wi-Fi control", value:backend.wifiControlAvailable ? (backend.wifiEnabled ? "On · demo" : "Off · demo") : "Unavailable", action:backend.wifiControlAvailable ? "wifi" : ""},
            {title:"Internet · OK to check", value:networkService.internetStatus, action:"internetCheck"}]
        case "picture": return [
            {title:"Picture mode", value:root.dev ? backend.pictureMode + " · demo" : "Panel control unavailable", action:root.dev ? "picture" : ""},
            {title:"Environment", value:environment.atmosphere, action:"environment"},
            {title:"Environment schedule", route:"environmentSchedule"},
            {title:"Performance profile", value:["Eco", "Balanced", "Premium"][preferences.graphicsQuality], action:"quality"},
            {title:"Animated wallpaper", value:preferences.animatedWallpaper ? "On" : "Off", action:"animated"},
            {title:"Window size", value:root.width + " × " + root.height}, {title:"Hardware output", value:"Unavailable"}]
        case "sound": return [
            {title:"Volume", value:backend.audioControlAvailable ? backend.volume + (root.dev ? " · demo" : "") : "System audio unavailable", action:backend.audioControlAvailable ? "volume" : ""},
            {title:"Mute", value:backend.muteControlAvailable ? (backend.muted ? "On" : "Off") + (root.dev ? " · demo" : "") : "Unavailable", action:backend.muteControlAvailable ? "mute" : ""},
            {title:"Audio device", value:backend.audioOutput}]
        case "storage": return [
            {title:"Host capacity", value:formatBytes(storageService.rootCapacity)},
            {title:"Available", value:formatBytes(storageService.rootAvailable)},
            {title:"Mounted volumes", value:String(storageService.volumes.length)},
            {title:"File Manager", route:"files"},
            {title:"Media library", route:"media"}]
        case "files": return fileRows()
        case "system": return [
            {title:"Operating system", value:systemService.operatingSystem},
            {title:"CPU model", value:systemService.cpuModel},
            {title:"Architecture", value:systemService.cpuArchitecture},
            {title:"CPU cores", value:String(systemService.cpuCores)},
            {title:"Total RAM", value:formatBytes(systemService.totalRam)},
            {title:"Available RAM", value:formatBytes(systemService.availableRam)},
            {title:"Process memory", value:formatBytes(systemService.processMemory)},
            {title:"More details", route:"systemMore"}]
        case "systemMore": return [
            {title:"Development host", value:systemService.hostKind},
            {title:"Storage capacity", value:formatBytes(systemService.storageCapacity)},
            {title:"Storage available", value:formatBytes(systemService.storageAvailable)},
            {title:"System uptime", value:systemService.uptimeSeconds >= 0 ? Math.floor(systemService.uptimeSeconds / 3600) + " hours" : "Unavailable"},
            {title:"Application version", value:systemService.applicationVersion},
            {title:"Backend version", value:systemService.backendVersion},
            {title:"HDMI capability", value:capabilityService.reasonFor("hdmiInput")},
            {title:"Date & time", route:"dateTime"}]
        case "dateTime": return [
            {title:"Time format", value:["System locale", "12-hour", "24-hour"][preferences.timeFormat], action:"timeFormat"},
            {title:"Date format", value:["Weekday and month", "Locale short", "Locale long"][preferences.dateFormat], action:"dateFormat"},
            {title:"Timezone", value:clockService.timezoneText + " · system"}]
        case "security": return [
            {title:"Telemetry", value:"Off · no collector"},
            {title:"Reduced motion", value:preferences.reducedMotion ? "On" : "Off", action:"motion"},
            {title:"Screen sharing privacy", route:"sharing"},
            {title:"Application isolation", value:"Required for external apps"}]
        case "power": return [{title:"Sleep timer", value:controls.sleepTimerStatus}, {title:"Restart", value:root.dev ? "Simulated" : "Unavailable", action:"restart"}, {title:"Shut down", value:root.dev ? "Simulated" : "Unavailable", action:"shutdown"}]
        case "inputs": return [{title:"TV", value:root.dev ? (backend.input === "TV" ? "Selected · demo" : "Demo") : "Hardware unverified", action:"input", id:"TV"},
            {title:"HDMI 1", value:root.dev ? (backend.input === "HDMI 1" ? "Selected · demo" : "Demo") : "Hardware unverified", action:"input", id:"HDMI 1"},
            {title:"HDMI 2", value:root.dev ? (backend.input === "HDMI 2" ? "Selected · demo" : "Demo") : "Hardware unverified", action:"input", id:"HDMI 2"},
            {title:"AV", value:root.dev ? (backend.input === "AV" ? "Selected · demo" : "Demo") : "Hardware unverified", action:"input", id:"AV"}]
        case "media": return [
            {title:"Browse local files", route:"files"},
            {title:"Selected media", value:mediaService.source.toString() || "None"},
            {title:"Playback", value:mediaService.error || mediaService.state, action:mediaService.kind === "audio" || mediaService.kind === "video" ? "mediaToggle" : ""},
            {title:"Position", value:Math.floor(mediaService.position / 1000) + " / " + Math.floor(mediaService.duration / 1000) + " s", action:mediaService.kind === "audio" || mediaService.kind === "video" ? "mediaSeek" : ""},
            {title:"View fullscreen", value:mediaService.kind === "video" || mediaService.kind === "image" ? "OK to open" : "Unavailable", action:mediaService.kind === "video" || mediaService.kind === "image" ? "mediaFullscreen" : ""},
            {title:"Stop", value:mediaService.kind ? "OK to stop" : "No media", action:"mediaStop"}]
        default: return []
        }
    }
    function heading(screen) {
        if (screen === "weather") return "Weather"
        const names = {settings:"Settings", network:"Network", picture:"Display & picture", environmentSchedule:"Environment schedule", remoteDevices:"Remote & Devices", sound:"Sound", storage:"Storage", files:"File Manager", system:"System information", systemMore:"System details", dateTime:"Date & time", security:"Security & privacy", power:"Power", inputs:"HDMI Inputs", media:"Media Player"}
        return names[screen] || "KiranLillyMinnu♡"
    }
    function formatBytes(bytes) {
        if (bytes < 0) return "Unavailable"
        if (bytes < 1024) return bytes + " B"
        const units = ["KiB", "MiB", "GiB", "TiB"]
        let value = bytes
        let index = -1
        do { value /= 1024; index++ } while (value >= 1024 && index < units.length - 1)
        return value.toFixed(value >= 10 ? 1 : 2) + " " + units[index]
    }
    function fileRows() {
        const rows = [{title:"Location", value:fileBrowser.directory || fileBrowser.error, action:fileBrowser.directory !== fileBrowser.rootPath ? "fileUp" : ""}]
        const offset = filePage * 5
        const count = fileBrowser.count
        for (let i = offset; i < Math.min(count, offset + 5); ++i) {
            const entry = fileBrowser.entry(i)
            rows.push({title:entry.name, value:entry.directory ? "Folder" : formatBytes(entry.size), action:"fileOpen", path:entry.path, directory:entry.directory})
        }
        if (filePage > 0) rows.push({title:"Previous page", action:"filePrev"})
        if (count > offset + 5 || fileBrowser.hasMore) rows.push({title:"Next page", action:"fileNext"})
        return rows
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
        case "internetCheck": networkService.checkInternetConnectivity(); break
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
        case "restart": if (root.dev) { pendingPower = "Restart"; dialogChoice = 0 } else backend.powerAction("Restart"); break
        case "shutdown": if (root.dev) { pendingPower = "Power off"; dialogChoice = 0 } else backend.powerAction("Power off"); break
        case "input": backend.selectInput(row.id); break
        case "media": backend.openMedia(row.title); break
        case "mediaToggle": mediaService.togglePlayback(); break
        case "mediaSeek": mediaService.seek(mediaService.position + 10000); break
        case "mediaStop": mediaService.stop(); break
        case "mediaFullscreen": mediaFullscreen = true; break
        case "fileUp": if (fileBrowser.goUp()) { filePage = 0; fileBrowser.loadNextBatch(); navigation.setIndex(0, rows.length) } break
        case "fileOpen":
            if (row.directory) { if (fileBrowser.openDirectory(row.path)) { filePage = 0; fileBrowser.loadNextBatch(); navigation.setIndex(0, rows.length) } }
            else if (mediaService.openFile(row.path)) { navigation.go("media"); mediaFullscreen = mediaService.kind === "image" || mediaService.kind === "video" }
            else backend.playbackUnavailable()
            break
        case "fileNext":
            if (fileBrowser.count <= (filePage + 1) * 5 && fileBrowser.hasMore) fileBrowser.loadNextBatch()
            if (fileBrowser.count > (filePage + 1) * 5) { filePage++; navigation.setIndex(0, rows.length) }
            break
        case "filePrev": filePage = Math.max(0, filePage - 1); navigation.setIndex(0, rows.length); break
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
    function selectHeaderTab(index) {
        tabIndex = index
        clockFocused = false
        if (page === "home") homeZone = "tabs"
        if (index === 0) navigation.home()
        else if (index === 1) navigation.go("streaming")
        else if (index === 2) navigation.go("inputs")
        else if (index === 3) navigation.go("media")
        else navigation.go("settings")
        if (page !== "home") headerZone = "tabs"
        else homeZone = "tabs"
    }
    function activateTool(index) {
        toolIndex = index
        if (index < 2) { navigation.go("inputs"); navigation.setIndex(index + 1, 4) }
        else if (index === 2) openAppId("livetv")
        else if (index === 3) openAppId("media")
        else if (index === 4) openAppId("sharing")
        else openAppId("settings")
    }
    function activateHero(index) {
        if (dockIndex === 6) { navigation.go("applications"); return }
        const id = ["netflix","youtube","jiohotstar","primevideo","browser","photos"][dockIndex]
        if (index === 0 && applications.applications.some(function(app) { return app.id === id && app.available })) openAppId(id)
        else heroDetails = !heroDetails
    }
    function handleHomeAction(action) {
        if (homeZone === "status") {
            if (action === "select") overlay.show()
            else if (action === "left") { homeZone = "tabs"; tabIndex = 4 }
            else if (action === "down" || action === "back") homeZone = "dock"
            return
        }
        if (homeZone === "tabs") {
            if (action === "left") tabIndex = Math.max(0, tabIndex - 1)
            else if (action === "right") { if (tabIndex === 4) homeZone = "status"; else tabIndex++ }
            else if (action === "select") selectHeaderTab(tabIndex)
            else if (action === "down") homeZone = "hero"
            else if (action === "back") homeZone = "dock"
            return
        }
        if (homeZone === "hero") {
            if (action === "left") heroActionIndex = 0
            else if (action === "right") heroActionIndex = 1
            else if (action === "up") homeZone = "status"
            else if (action === "down" || action === "back") homeZone = "dock"
            else if (action === "select") activateHero(heroActionIndex)
            return
        }
        if (homeZone === "tools") {
            if (action === "left") toolIndex = Math.max(0, toolIndex - 1)
            else if (action === "right") toolIndex = Math.min(5, toolIndex + 1)
            else if (action === "up" || action === "back") homeZone = "dock"
            else if (action === "select") activateTool(toolIndex)
            return
        }
        if (action === "left") dockIndex = Math.max(0, dockIndex - 1)
        else if (action === "right") dockIndex = Math.min(6, dockIndex + 1)
        else if (action === "up") { homeZone = "status"; clockFocused = true }
        else if (action === "down") homeZone = "tools"
        else if (action === "select") { if (dockIndex === 6) navigation.go("applications"); else activateHero(0) }
        else if (action === "back") navigation.back()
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
        if (mediaFullscreen) {
            if (action === "back") { mediaFullscreen = false; mediaService.stop() }
            else if (action === "home") { mediaFullscreen = false; mediaService.stop(); navigation.home() }
            else if (action === "select" || action === "playPause") mediaService.togglePlayback()
            else if (action === "stop") { mediaFullscreen = false; mediaService.stop() }
            else if (action === "left" || action === "right") mediaService.seek(mediaService.position + (action === "right" ? 10000 : -10000))
            else if (action === "volumeUp") backend.volumeStep(5)
            else if (action === "volumeDown") backend.volumeStep(-5)
            else if (action === "mute") backend.toggleMute()
            return
        }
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
        if (action === "home") { clockFocused = false; homeZone = "dock"; overlay.hide(); launchVeil.cancel(); lastLaunchedId = ""; organizing = false; navigation.home(); return }
        if (action === "mute") { backend.toggleMute(); return }
        if (action === "volumeUp") { backend.volumeStep(5); return }
        if (action === "volumeDown") { backend.volumeStep(-5); return }
        if (action === "stop" && page === "media") { mediaService.stop(); return }
        if (action === "channelUp" || action === "channelDown" || action === "stop") { backend.playbackUnavailable(); return }
        if (action === "powerRequest") { if (root.dev) { pendingPower = "Power off"; dialogChoice = 0 } else backend.powerAction("Power off"); return }
        if (overlay.open) {
            if (action === "back") overlay.hide()
            else if (action === "select") useRow(controlRows[overlay.index])
            else if (action === "left" || action === "right") {
                if (overlay.index === 3) backend.volumeStep(action === "right" ? 5 : -5)
                else overlay.move(action === "right" ? 1 : -1, controlRows.length)
            } else if (action === "up" || action === "down") overlay.move(action === "down" ? 1 : -1, controlRows.length)
            return
        }
        if (page === "home") {
            handleHomeAction(action)
            clockFocused = homeZone === "status"
            return
        }
        if (headerZone === "tabs") {
            if (action === "left") tabIndex = Math.max(0, tabIndex - 1)
            else if (action === "right") { if (tabIndex === 4) { headerZone = "status"; clockFocused = true } else tabIndex++ }
            else if (action === "select") selectHeaderTab(tabIndex)
            else if (action === "down" || action === "back") headerZone = "content"
            return
        }
        if (headerZone === "status") {
            if (action === "select") { overlay.show(); return }
            if (action === "down" || action === "back") { clockFocused = false; headerZone = "content"; return }
            if (action === "left") { clockFocused = false; headerZone = "tabs"; tabIndex = 4; return }
            if (action === "left" || action === "right" || action === "up") return
        }
        if (action === "playPause" && page === "media") { mediaService.togglePlayback(); return }
        if (action === "playPause" || action === "next" || action === "previous") { backend.playbackUnavailable(); return }
        if (action === "up" && page !== "boot" && navigation.index < (page === "applications" || page === "streaming" ? 6 : 1)) { clockFocused = true; headerZone = "status"; return }
        if (page === "boot") { if (action === "select" || action === "back") navigation.home(); return }
        if (action === "back") {
            if (organizing) organizing = false
            else if (page === "files" && fileBrowser.directory !== fileBrowser.rootPath) { fileBrowser.goUp(); fileBrowser.loadNextBatch(); filePage = 0; navigation.setIndex(0, rows.length) }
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
        if (action === "organize" && page === "applications") { organizing = !organizing; return }
        const isHome = page === "applications" || page === "streaming"
        if (page === "weather" && (action === "left" || action === "right")) {
            const delta = action === "right" ? 0.1 : -0.1
            if (navigation.index === 1) weather.setLocation(weather.latitude + delta, weather.longitude)
            if (navigation.index === 2) weather.setLocation(weather.latitude, weather.longitude + delta)
            return
        }
        const count = isHome ? (page === "streaming" ? 6 : applications.applications.length) : (page === "sharing" ? 7 : rows.length)
        const columns = isHome ? 6 : 1
        if (action === "select") {
            if (isHome) {
                if (page === "streaming") openAppId(["netflix","youtube","jiohotstar","primevideo","browser","photos"][navigation.index])
                else activateApp(navigation.index)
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
    WallpaperSurface { suspended: root.visibility === Window.Minimized || root.visibility === Window.Hidden || root.mediaFullscreen; variant: preferences.wallpaper; quality: preferences.graphicsQuality }
    Item {
        anchors.fill: parent; visible: page === "boot"
        Text { anchors.centerIn: parent; text: "KiranLillyMinnu♡"; color: Design.ThemeTokens.text; font.pixelSize: 47 * u; font.letterSpacing: 0; font.weight: Font.Normal }
        Text { anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom; anchors.bottomMargin: 75 * u; text: "A more considered way to watch"; color: Design.ThemeTokens.muted; font.pixelSize: 14 * u }
        MouseArea { anchors.fill: parent; onClicked: navigation.home() }
    }
    Timer { interval: 15000; running: page === "boot"; repeat: false; onTriggered: navigation.home() }
    Item {
        anchors.fill: parent; visible: page !== "boot" && !mediaFullscreen
        GlobalHeader {
            id: globalHeader
            unit: root.u; focusZone: root.page === "home" ? root.homeZone : root.headerZone
            tabIndex: root.tabIndex
            reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality
            timeText: clockService.timeText; dateText: clockService.dateText
            wifiEnabled: networkService.connected; networkLabel: networkService.connected ? "Local network" : "Offline"; rain: weather.raining
            onTabSelected: function(index) { root.selectHeaderTab(index) }
            onStatusSelected: { if (root.page === "home") root.homeZone = "status"; else root.headerZone = "status"; root.clockFocused = true; overlay.show() }
        }
        ScreenTransition {
            route: root.page; reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality
        Loader {
            anchors.fill: parent; active: page === "home" || page === "controlCentre" || page === "quickSettings"
            sourceComponent: HomeView {
                unit: root.u; apps: applications.applications; recent: applications.recent
                focusZone: root.homeZone; dockIndex: root.dockIndex; toolIndex: root.toolIndex; heroActionIndex: root.heroActionIndex
                showDetails: root.heroDetails; inputName: backend.input; sharingStatus: sharing.state
                reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality
                onActivated: function(id) { root.openAppId(id) }
                onAppsActivated: navigation.go("applications")
                onToolActivated: function(index) { root.activateTool(index) }
                onHeroActionActivated: function(index) { root.activateHero(index) }
            }
        }
        Loader {
            anchors.fill: parent; active: page === "applications" || page === "streaming"
            sourceComponent: ApplicationLibraryView {
                unit: root.u; apps: applications.applications; focusedIndex: root.clockFocused ? -1 : navigation.index
                streaming: page === "streaming"; reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality
                onActivated: function(id) { root.openAppId(id) }
            }
        }
        Loader {
            anchors.fill: parent; active: page === "sharing"
            sourceComponent: SharingView { unit: root.u; focusedIndex: navigation.index; service: sharing; reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality; onActivated: function(index) { navigation.setIndex(index, 7); root.sharingAction(index) } }
        }
        Loader {
            anchors.fill: parent; active: page !== "home" && page !== "applications" && page !== "streaming" && page !== "controlCentre" && page !== "quickSettings" && page !== "sharing" && page !== "boot"
            sourceComponent: SettingsView { unit: root.u; heading: root.heading(root.page); rows: root.rows; focusedIndex: navigation.index; reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality; onActivated: function(index) { navigation.setIndex(index, root.rows.length); root.useRow(root.rows[index]) } }
        }
        }
        Text { visible: root.dev && page !== "home"; anchors.right: parent.right; anchors.rightMargin: Design.ThemeTokens.safe * u; anchors.bottom: parent.bottom; anchors.bottomMargin: 21 * u; text: "C  CONTROL CENTRE     ESC  BACK"; color: Design.ThemeTokens.soft; font.pixelSize: 11 * u }
    }
    Rectangle {
        anchors.fill: parent; visible: mediaFullscreen; color: "#080D15"
        Image { anchors.fill: parent; visible: mediaService.kind === "image"; source: visible ? mediaService.source : ""; fillMode: Image.PreserveAspectFit; asynchronous: true }
        Loader { anchors.fill: parent; active: mediaFullscreen && mediaService.kind === "video"; source: "components/LocalVideoPreview.qml" }
        Text { anchors.left: parent.left; anchors.bottom: parent.bottom; anchors.margins: 26 * u; text: mediaService.error || "Back · Close   OK · Pause/Play"; color: Design.ThemeTokens.text; font.pixelSize: 17 * u }
    }
    ControlCentreOverlay {
        open: overlay.open; focusedIndex: overlay.index; values: root.controlRows; unit: root.u
        reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality
        onSelected: function(index) { overlay.select(index, root.controlRows.length); root.useRow(root.controlRows[index]) }
        onDismissed: overlay.hide()
    }
    LaunchVeil { id: launchVeil; reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality }
    NotificationOverlay { message: overlay.open || root.dialogOpen ? "" : (applications.message || backend.message); unit: root.u; reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality }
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
