import QtQuick 2.15
import "." as Design

Item {
    id: surface
    objectName: "wallpaperSurface"
    readonly property bool videoActive: videoLoader.active
    readonly property bool videoPlayingRequested: videoLoader.item ? videoLoader.item.running : false
    readonly property bool videoRequested: preferences.videoRequested
    readonly property bool layersRunning: atmosphere.running
    readonly property real edgeShadeOpacity: environment.atmosphere === "Day" ? 0.24 : environment.atmosphere === "Morning" ? 0.3 : environment.atmosphere === "Evening" ? 0.38 : 0.48
    property bool suspended: false
    property bool failed: false
    property string failureReason: ""
    property int variant: 0
    property int quality: 1
    anchors.fill: parent
    Rectangle { anchors.fill: parent; color: Design.ThemeTokens.ink }
    Image {
        anchors.fill: parent
        visible: true
        source: "qrc:/assets/wallpaper/cottage.jpg"
        sourceSize.width: 1280; sourceSize.height: 720
        fillMode: Image.PreserveAspectCrop
        asynchronous: true; cache: true; smooth: surface.quality === 2
    }
    Loader {
        id: videoLoader
        anchors.fill: parent
        active: surface.videoRequested && videoWallpaperAvailable && !surface.failed
        source: active ? "VideoWallpaper.qml" : ""
        onLoaded: item.running = !surface.suspended
        onStatusChanged: if (status === Loader.Error) { surface.failureReason = "VideoWallpaper component failed to load"; surface.failed = true; console.warn("Wallpaper:", surface.failureReason) }
        Connections { target: videoLoader.item; function onFailed(reason) { surface.failureReason = reason; surface.failed = true; console.warn("Wallpaper:", reason) } }
    }
    onSuspendedChanged: if (videoLoader.item) videoLoader.item.running = !suspended
    AtmosphereLayer {
        id: atmosphere
        anchors.fill: parent
        running: !surface.suspended && preferences.animatedWallpaper && !preferences.reducedMotion && (surface.quality === 1 || (surface.quality === 2 && (!videoWallpaperAvailable || surface.failed || environment.atmosphere === "Rain")))
        lightingPulse: surface.quality === 1 || !videoWallpaperAvailable || surface.failed
        rain: environment.atmosphere === "Rain"
    }
    Rectangle {
        anchors.fill: parent
        color: environment.atmosphere === "Morning" ? "#22ffe7ba" : environment.atmosphere === "Day" ? "#16fff7dd" : environment.atmosphere === "Evening" ? "#25de8644" : environment.atmosphere === "Rain" ? "#6655626f" : "#6610214b"
        Behavior on color { ColorAnimation { duration: preferences.reducedMotion ? 0 : 2000 } }
    }
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0; color: "#49080b16" }
            GradientStop { position: 0.47; color: "#64080b16" }
            GradientStop { position: 1; color: "#e6080b16" }
        }
    }
    Rectangle {
        objectName: "adaptiveEdgeShade"
        x: surface.width * 0.65; y: 0
        width: surface.width * 0.35; height: surface.height
        opacity: surface.edgeShadeOpacity
        Behavior on opacity { NumberAnimation { duration: preferences.reducedMotion ? 0 : 2000 } }
        gradient: Gradient {
            orientation: Gradient.Horizontal
            GradientStop { position: 0; color: "#00080b16" }
            GradientStop { position: 1; color: "#a0080b16" }
        }
    }
}
