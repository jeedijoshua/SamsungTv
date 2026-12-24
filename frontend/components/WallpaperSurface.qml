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
        visible: surface.quality > 0
        source: surface.variant === 0 ? "qrc:/assets/wallpaper/dusk.svg" : "qrc:/assets/wallpaper/nocturne.svg"
        sourceSize.width: 1920; sourceSize.height: 1080
        fillMode: Image.PreserveAspectCrop
        asynchronous: true; cache: true; smooth: surface.quality === 2
    }
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0; color: "#69080b16" }
            GradientStop { position: 0.47; color: "#78080b16" }
            GradientStop { position: 1; color: "#e6080b16" }
        }
    }
}
