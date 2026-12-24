import QtQuick 2.15
import "." as Design

Item {
    id: surface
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
}
