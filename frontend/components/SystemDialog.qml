import QtQuick 2.15
import "." as Design

Item {
    id: dialog
    property bool open: false
    property string heading: "Confirm action"
    property string detail: ""
    property string rejectLabel: "Cancel"
    property string acceptLabel: "Confirm"
    property real panelHeight: 240
    property int choice: 1
    property real unit: 1
    property bool reducedMotion: false
    property int quality: 1
    signal accepted()
    signal rejected()
    anchors.fill: parent; z: 40
    visible: opacity > 0; enabled: open
    opacity: open ? 1 : 0
    Behavior on opacity { NumberAnimation { duration: Design.MotionTokens.duration(220, dialog.reducedMotion, dialog.quality) } }
    MouseArea { anchors.fill: parent; acceptedButtons: Qt.AllButtons }
    Rectangle { anchors.fill: parent; color: Design.ThemeTokens.scrim }
    Design.GlassSurface {
        width: 470 * unit; height: dialog.panelHeight * unit; anchors.centerIn: parent
        radius: Design.ThemeTokens.radiusLarge * unit
        strong: true; modal: true; quality: dialog.quality; reducedMotion: dialog.reducedMotion
        scale: dialog.open ? 1 : 0.96
        Behavior on scale { NumberAnimation { duration: Design.MotionTokens.duration(220, dialog.reducedMotion, dialog.quality); easing.type: Design.MotionTokens.easing } }
        Text { x: 30 * unit; y: 28 * unit; text: dialog.heading; color: Design.ThemeTokens.text; font.pixelSize: 25 * unit; font.weight: Font.DemiBold }
        Text { x: 30 * unit; y: 75 * unit; width: parent.width - 60 * unit; text: dialog.detail; color: Design.ThemeTokens.muted; font.pixelSize: 15 * unit; wrapMode: Text.WordWrap }
        Row {
            x: 30 * unit; y: (dialog.panelHeight - 77) * unit; spacing: 12 * unit
            Repeater {
                model: [{title:dialog.rejectLabel, idx:0}, {title:dialog.acceptLabel, idx:1}]
                delegate: FocusSurface {
                    width: 199 * unit; height: 50 * unit; radius: 12 * unit
                    focused: dialog.choice === modelData.idx
                    reducedMotion: dialog.reducedMotion; quality: dialog.quality
                    Text { anchors.centerIn: parent; text: modelData.title; color: Design.ThemeTokens.text; font.pixelSize: 16 * unit; font.weight: Font.DemiBold }
                    MouseArea { anchors.fill: parent; onClicked: modelData.idx === 1 ? dialog.accepted() : dialog.rejected() }
                }
            }
        }
    }
}
