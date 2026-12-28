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
    property bool mediaVideoSurface: false
    onMediaFullscreenChanged: if (!mediaFullscreen) mediaVideoSurface = false
    property int mediaControlIndex: 0
    property real mediaScrubFraction: -1
    property string pendingPower: ""
    property int dialogChoice: 0
    property int pairingChoice: 0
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
        if (page !== "media" && mediaFullscreen) { mediaFullscreen = false; mediaVideoSurface = false }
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
        {title:root.page === "media" && mediaService.kind ? "Media volume" : "System volume", value:root.page === "media" && mediaService.kind ? mediaService.volume + "%" : (backend.audioControlAvailable ? backend.volume + (root.dev ? " · demo" : "") : "System audio unavailable"), action:root.page === "media" && mediaService.kind || backend.audioControlAvailable ? "volume" : ""},
        {title:root.page === "media" && mediaService.kind ? "Media mute" : "System mute", value:root.page === "media" && mediaService.kind ? (mediaService.muted ? "Muted" : "On") : (backend.muteControlAvailable ? (backend.muted ? "Muted" : "On") + (root.dev ? " · demo" : "") : "Unavailable"), action:root.page === "media" && mediaService.kind || backend.muteControlAvailable ? "mute" : ""},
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
            {title:"Phone remote · OK to toggle", value:phonePairing.status, action:"remoteToggle"},
            {title:"Local address", value:phonePairing.localAddress || phonePairing.error || "Unavailable"},
            {title:"Pair a phone", route:"remotePairing"},
            {title:"Pending approval", value:phonePairing.pendingDevice || "None", action:"remoteApprove"},
            {title:"Reject request", value:phonePairing.pendingDevice ? "OK to reject" : "None", action:"remoteReject"},
            {title:"Authorized devices", value:phonePairing.connectedDevice, route:"remoteAuthorized"},
            {title:"Disconnect all", value:phonePairing.activeSessions ? "OK to revoke" : "None", action:"remoteDisconnect"}]
        case "remotePairing": return [
            {title:"Connection", value:phonePairing.status},
            {title:"Generate pairing code", value:phonePairing.enabled ? "OK to refresh" : "Enable first", action:"remotePair"},
            {title:"Expires in", value:phonePairing.expiresInSeconds ? phonePairing.expiresInSeconds + " seconds" : "No active code"},
            {title:"Pending device", value:phonePairing.pendingDevice || "None"},
            {title:"Approve device", value:phonePairing.pendingDevice ? "OK to approve" : "None", action:"remoteApprove"},
            {title:"Reject device", value:phonePairing.pendingDevice ? "OK to reject" : "None", action:"remoteReject"},
            {title:"Connection error", value:phonePairing.error || "None"}]
        case "remoteAuthorized": {
            const devices = phonePairing.devices
            const list = [{title:"Authorized phones", value:devices.length + " device(s)"}]
            for (let i = 0; i < devices.length; ++i) list.push({title:devices[i].name, value:(devices[i].connected ? "Connected" : "Offline") + " · OK to revoke", action:"remoteRevoke", id:devices[i].id, device:devices[i]})
            list.push({title:"Disconnect all", action:"remoteDisconnect"})
            return list
        }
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
            {title:mediaService.playing ? "Pause" : "Play / resume", value:mediaService.error || mediaService.state, action:mediaService.kind === "audio" || mediaService.kind === "video" ? "mediaToggle" : ""},
            {title:"Position", value:mediaService.seekable ? Math.floor(mediaService.position / 1000) + " / " + Math.floor(mediaService.duration / 1000) + " s" : "Seek unavailable", action:mediaService.seekable ? "mediaSeek" : ""},
            {title:"View fullscreen", value:mediaService.kind === "video" || mediaService.kind === "image" ? "OK to open" : "Unavailable", action:mediaService.kind === "video" || mediaService.kind === "image" ? "mediaFullscreen" : ""},
            {title:"Stop", value:mediaService.kind ? "OK to stop" : "No media", action:"mediaStop"}]
        default: return []
        }
    }
    function remoteDeviceDetails() {
        if (page !== "remoteAuthorized") return ""
        const row = rows[navigation.index]
        if (!row || !row.device) return "Choose a remembered phone to view its details."
        const d = row.device
        return (d.connected ? "Connected" : "Offline") + "\nPaired: " + d.pairedAt.slice(0, 16) + "\nLast connected: " + d.lastSeen.slice(0, 16) + "\nExpires: " + d.expiresAt.slice(0, 16)
    }
    function heading(screen) {
        if (screen === "weather") return "Weather"
        const names = {settings:"Settings", network:"Network", picture:"Display & picture", environmentSchedule:"Environment schedule", remoteDevices:"Remote & Devices", remotePairing:"Phone pairing", remoteAuthorized:"Authorized phones", sound:"Sound", storage:"Storage", files:"File Manager", system:"System information", systemMore:"System details", dateTime:"Date & time", security:"Security & privacy", power:"Power", inputs:"HDMI Inputs", media:"Media Player"}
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
        case "volume": adjustCurrentVolume(5); break
        case "mute": toggleCurrentMute(); break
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
        case "remoteToggle": if (phonePairing.enabled) phonePairing.disable(); else phonePairing.enable(); break
        case "remotePair": phonePairing.beginPairing(); break
        case "remoteApprove": phonePairing.approvePending(true); break
        case "remoteReject": phonePairing.approvePending(false); break
        case "remoteRevoke": phonePairing.revokeDevice(row.id); break
        case "remoteDisconnect": phonePairing.disconnectAll(); break
        case "mediaFullscreen": mediaFullscreen = true; break
        case "fileUp": if (fileBrowser.goUp()) { filePage = 0; fileBrowser.loadNextBatch(); navigation.setIndex(0, rows.length) } break
        case "fileOpen":
            if (row.directory) { if (fileBrowser.openDirectory(row.path)) { filePage = 0; fileBrowser.loadNextBatch(); navigation.setIndex(0, rows.length) } }
            else if (mediaService.openFile(row.path)) { mediaControlIndex = 0; mediaVideoSurface = mediaService.kind === "video"; navigation.go("media"); mediaFullscreen = mediaService.kind === "image" || mediaVideoSurface }
            else backend.playbackUnavailable()
            break
        case "fileNext":
            if (fileBrowser.count <= (filePage + 1) * 5 && fileBrowser.hasMore) fileBrowser.loadNextBatch()
            if (fileBrowser.count > (filePage + 1) * 5) { filePage++; navigation.setIndex(0, rows.length) }
            break
        case "filePrev": filePage = Math.max(0, filePage - 1); navigation.setIndex(0, rows.length); break
        }
    }
    function adjustCurrentVolume(delta) {
        if (page === "media" && (mediaService.kind === "audio" || mediaService.kind === "video")) mediaService.adjustVolume(delta)
        else backend.volumeStep(delta)
    }
    function toggleCurrentMute() {
        if (page === "media" && (mediaService.kind === "audio" || mediaService.kind === "video")) mediaService.toggleMute()
        else backend.toggleMute()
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
        if (phonePairing.awaitingApproval) {
            if (action === "left" || action === "up") pairingChoice = 0
            else if (action === "right" || action === "down") pairingChoice = 1
            else if (action === "select") phonePairing.approvePending(pairingChoice === 1)
            else if (action === "back" || action === "home") phonePairing.approvePending(false)
            return
        }
        if (mediaFullscreen) {
            if (overlay.open) {
                if (action === "back" || action === "control") overlay.hide()
                else if (action === "select") useRow(controlRows[overlay.index])
                else if (action === "left" || action === "right") {
                    if (overlay.index === 3) mediaService.adjustVolume(action === "right" ? 5 : -5)
                    else overlay.move(action === "right" ? 1 : -1, controlRows.length)
                } else if (action === "up" || action === "down") overlay.move(action === "down" ? 1 : -1, controlRows.length)
                else if (action === "home") { overlay.hide(); mediaFullscreen = false; mediaService.stop(); navigation.home() }
                else if (action === "volumeUp") mediaService.adjustVolume(5)
                else if (action === "volumeDown") mediaService.adjustVolume(-5)
                else if (action === "mute") mediaService.toggleMute()
                return
            }
            if (action === "control") { overlay.show(); return }
            if (mediaService.kind === "image" && (action === "select" || action === "back" || action === "stop")) {
                mediaFullscreen = false; mediaService.stop(); return
            }
            if (action === "back") { mediaFullscreen = false; mediaService.stop() }
            else if (action === "home") { mediaFullscreen = false; mediaService.stop(); navigation.home() }
            else if (action === "playPause") mediaService.togglePlayback()
            else if ((action === "previous" || action === "next" || action === "seekBack" || action === "seekForward") && mediaService.seekable)
                mediaService.seek(mediaService.position + ((action === "previous" || action === "seekBack") ? -10000 : 10000))
            else if (action === "select") {
                if (mediaControlIndex === 0) mediaService.togglePlayback()
                else if (mediaControlIndex === 1 && mediaService.seekable) mediaService.seek(mediaService.position - 10000)
                else if (mediaControlIndex === 2 && mediaService.seekable) mediaService.seek(mediaService.position + 10000)
                else if (mediaControlIndex === 3) mediaService.toggleMute()
                else if (mediaControlIndex === 4) mediaService.adjustVolume(5)
                else if (mediaControlIndex === 5) { mediaFullscreen = false; mediaService.stop() }
                else if (mediaControlIndex === 6) { mediaFullscreen = false; mediaService.stop() }
                else if (mediaControlIndex === 7) mediaService.seek(mediaService.position + 10000)
            }
            else if (action === "stop") { mediaFullscreen = false; mediaService.stop() }
            else if (action === "left" || action === "right") {
                if (mediaControlIndex === 7 && mediaService.seekable) mediaService.seek(mediaService.position + (action === "right" ? 10000 : -10000))
                else if (mediaControlIndex === 4) mediaService.adjustVolume(action === "right" ? 5 : -5)
                else mediaControlIndex = Math.max(0, Math.min(6, mediaControlIndex + (action === "right" ? 1 : -1)))
            }
            else if (action === "up") mediaControlIndex = 7
            else if (action === "down") mediaControlIndex = 0
            else if (action === "volumeUp") mediaService.adjustVolume(5)
            else if (action === "volumeDown") mediaService.adjustVolume(-5)
            else if (action === "mute") mediaService.toggleMute()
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
        if (overlay.open && action !== "home" && action !== "volumeUp" && action !== "volumeDown" && action !== "mute") {
            if (action === "back") overlay.hide()
            else if (action === "select") useRow(controlRows[overlay.index])
            else if (action === "left" || action === "right") {
                if (overlay.index === 3) adjustCurrentVolume(action === "right" ? 5 : -5)
                else overlay.move(action === "right" ? 1 : -1, controlRows.length)
            } else if (action === "up" || action === "down") overlay.move(action === "down" ? 1 : -1, controlRows.length)
            return
        }
        if (action === "inputs") { clockFocused = false; overlay.hide(); navigation.go("inputs"); return }
        if (action === "home") { clockFocused = false; homeZone = "dock"; overlay.hide(); launchVeil.cancel(); lastLaunchedId = ""; organizing = false; navigation.home(); return }
        if (action === "mute") { toggleCurrentMute(); return }
        if (action === "volumeUp") { adjustCurrentVolume(5); return }
        if (action === "volumeDown") { adjustCurrentVolume(-5); return }
        if (action === "stop" && mediaService.kind) { mediaService.stop(); return }
        if (action === "channelUp" || action === "channelDown" || action === "stop") { backend.playbackUnavailable(); return }
        if (action === "powerRequest") { if (root.dev) { pendingPower = "Power off"; dialogChoice = 0 } else backend.powerAction("Power off"); return }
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
        if (action === "playPause" && mediaService.kind) { mediaService.togglePlayback(); return }
        if ((action === "next" || action === "previous" || action === "seekBack" || action === "seekForward") && mediaService.kind && mediaService.seekable) {
            mediaService.seek(mediaService.position + ((action === "previous" || action === "seekBack") ? -10000 : 10000)); return
        }
        if (action === "playPause" || action === "next" || action === "previous" || action === "seekBack" || action === "seekForward") { backend.playbackUnavailable(); return }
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
            sourceComponent: SettingsView { unit: root.u; heading: root.heading(root.page); rows: root.rows; qrSource: root.page === "remotePairing" ? phonePairing.qrImage : ""; manualUrl: root.page === "remotePairing" ? phonePairing.pairingUrl : ""; infoText: root.remoteDeviceDetails(); focusedIndex: navigation.index; reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality; onActivated: function(index) { navigation.setIndex(index, root.rows.length); root.useRow(root.rows[index]) } }
        }
        }
        Text { visible: root.dev && page !== "home"; anchors.right: parent.right; anchors.rightMargin: Design.ThemeTokens.safe * u; anchors.bottom: parent.bottom; anchors.bottomMargin: 21 * u; text: "C  CONTROL CENTRE     ESC  BACK"; color: Design.ThemeTokens.soft; font.pixelSize: 11 * u }
    }
    Rectangle {
        anchors.fill: parent; visible: mediaFullscreen; color: "#080D15"
        Image { anchors.fill: parent; visible: mediaService.kind === "image"; source: visible ? mediaService.source : ""; fillMode: Image.PreserveAspectFit; asynchronous: true }
        Loader { anchors.fill: parent; active: mediaFullscreen && mediaVideoSurface; source: "components/LocalVideoPreview.qml" }
        GlassSurface {
            anchors.left: parent.left; anchors.right: parent.right; anchors.bottom: parent.bottom
            anchors.margins: 34 * u; height: (mediaService.kind === "image" ? 64 : 130) * u
            materialUnit: u; quality: preferences.graphicsQuality; reducedMotion: preferences.reducedMotion; strong: true
            Text { visible: mediaService.kind === "image"; anchors.centerIn: parent; text: "Back or OK · Close image"; color: Design.ThemeTokens.text; font.pixelSize: 17 * u }
            Item {
                anchors.fill: parent; visible: mediaService.kind === "video"
                Rectangle {
                    id: mediaTimeline
                    x: 22 * u; y: 18 * u; width: parent.width - 44 * u; height: 9 * u; radius: height / 2
                    color: "#607080"; border.width: mediaControlIndex === 7 ? 2 * u : 0; border.color: Design.ThemeTokens.focus
                    Rectangle {
                        height: parent.height; radius: height / 2; color: Design.ThemeTokens.focus
                        width: parent.width * (mediaScrubFraction >= 0 ? mediaScrubFraction : mediaService.duration > 0 ? mediaService.position / mediaService.duration : 0)
                    }
                    MouseArea {
                        anchors.fill: parent; enabled: mediaService.seekable
                        onPressed: function(mouse) { mediaScrubFraction = Math.max(0, Math.min(1, mouse.x / width)); mediaControlIndex = 7 }
                        onPositionChanged: function(mouse) { if (pressed) mediaScrubFraction = Math.max(0, Math.min(1, mouse.x / width)) }
                        onReleased: { mediaService.seek(Math.round(mediaScrubFraction * mediaService.duration)); mediaScrubFraction = -1 }
                        onCanceled: mediaScrubFraction = -1
                    }
                }
                Text {
                    x: 22 * u; y: 34 * u; width: parent.width - 44 * u
                    text: (mediaService.error || mediaService.state) + "  ·  " + Math.floor(mediaService.position / 1000) + " / " + Math.floor(mediaService.duration / 1000) + " s"
                    color: Design.ThemeTokens.text; font.pixelSize: 15 * u; elide: Text.ElideRight
                }
                Row {
                    x: 22 * u; y: 66 * u; width: parent.width - 44 * u; spacing: 8 * u
                    Repeater {
                        model: [mediaService.playing ? "Pause" : mediaService.mediaStatus === "Finished" ? "Replay" : "Play", "−10 s", "+10 s", mediaService.muted ? "Unmute" : "Mute", "Volume " + mediaService.volume + "%", "Stop", "Exit"]
                        delegate: Rectangle {
                            width: (parent.width - 48 * u) / 7; height: 42 * u; radius: 9 * u
                            color: mediaControlIndex === index ? Design.ThemeTokens.rowFocused : Design.ThemeTokens.panel
                            border.color: mediaControlIndex === index ? Design.ThemeTokens.focus : Design.ThemeTokens.edge
                            border.width: mediaControlIndex === index ? 2 * u : 1 * u
                            Text { anchors.centerIn: parent; text: modelData; color: Design.ThemeTokens.text; opacity: (index === 1 || index === 2) && !mediaService.seekable ? 0.45 : 1; font.pixelSize: 15 * u }
                            MouseArea { anchors.fill: parent; onClicked: { mediaControlIndex = index; root.handleAction("select") } }
                        }
                    }
                }
            }
        }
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
    Connections { target: phonePairing; function onChanged() { if (!phonePairing.awaitingApproval) root.pairingChoice = 0 } }
    SystemDialog {
        objectName: "pairingApprovalDialog"
        z: 100; open: phonePairing.awaitingApproval; panelHeight: 330
        heading: "New Device Pairing Request"
        detail: "KiranLillyMinnu♡\n" + phonePairing.pendingDevice + " · " + phonePairing.pendingCategory + "\n" + phonePairing.rememberedCount + " of 5 devices remembered\nAllow this device to connect and control your television?\nExpires in " + phonePairing.expiresInSeconds + " seconds"
        rejectLabel: "Decline"; acceptLabel: "Allow & Remember"
        choice: root.pairingChoice; unit: root.u
        reducedMotion: preferences.reducedMotion; quality: preferences.graphicsQuality
        onAccepted: phonePairing.approvePending(true)
        onRejected: phonePairing.approvePending(false)
    }
    Timer { interval: 5000; running: !!(backend.message || applications.message); repeat: false; onTriggered: { backend.clearMessage(); applications.clearMessage() } }
}
