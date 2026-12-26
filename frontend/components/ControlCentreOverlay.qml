import QtQuick 2.15
import "." as Design

Item {
    id: centre
    objectName: "controlCentreOverlay"
    anchors.fill: parent
    property bool open: false
    property int focusedIndex: 0
    property var values: []
    property real unit: 1
    property bool reducedMotion: false
    property int quality: 1
    signal selected(int index)
    signal dismissed()
    z: 20
    visible: opacity > 0
    enabled: open
    opacity: open ? 1 : 0
    Behavior on opacity { NumberAnimation { duration: Design.MotionTokens.duration(centre.open ? Design.MotionTokens.panel : Design.MotionTokens.panelClose, centre.reducedMotion, centre.quality); easing.type: Design.MotionTokens.easing } }
    Rectangle { anchors.fill: parent; color: Design.ThemeTokens.scrim; opacity: centre.open ? 1 : 0 }
    MouseArea { anchors.fill: parent; onClicked: centre.dismissed() }
    Rectangle {
        id: panel
        width: 414 * unit; height: 644 * unit; y: 38 * unit
        x: centre.open ? centre.width - width - 40 * unit : centre.width + 20 * unit
        radius: Design.ThemeTokens.radiusLarge * unit
        color: Design.ThemeTokens.panelStrong
        border.width: 1; border.color: Design.ThemeTokens.edge
        Behavior on x { NumberAnimation { duration: Design.MotionTokens.duration(centre.open ? Design.MotionTokens.panel : Design.MotionTokens.panelClose, centre.reducedMotion, centre.quality); easing.type: Design.MotionTokens.easing } }
        MouseArea { anchors.fill: parent; onClicked: {} }
        Text { x: 21 * unit; y: 19 * unit; text: "Control Centre"; color: Design.ThemeTokens.text; font.pixelSize: 23 * unit; font.weight: Font.DemiBold }
        Text { x: 22 * unit; y: 52 * unit; text: "KiranLillyMinnu♡ · Preview"; color: Design.ThemeTokens.muted; font.pixelSize: 11 * unit }
        Row {
            x: 18 * unit; y: 87 * unit; spacing: 8 * unit
            Repeater {
                model: [{title:"Wi-Fi", icon:"wifi", idx:0}, {title:"Ethernet", icon:"ethernet", idx:1}, {title:"Bluetooth", icon:"bluetooth", idx:2}]
                delegate: FocusSurface {
                    width: 120 * unit; height: 72 * unit; radius: 14 * unit
                    focused: centre.focusedIndex === modelData.idx
                    reducedMotion: centre.reducedMotion; quality: centre.quality
                    SystemIcon { x: 13 * unit; y: 11 * unit; width: 24 * unit; height: 24 * unit; symbol: modelData.icon }
                    Text { x: 13 * unit; y: 42 * unit; text: modelData.title; color: Design.ThemeTokens.text; font.pixelSize: 13 * unit; font.weight: Font.Medium }
                    MouseArea { anchors.fill: parent; onPressed: parent.pressed = true; onReleased: parent.pressed = false; onCanceled: parent.pressed = false; onClicked: centre.selected(modelData.idx) }
                }
            }
        }
        VolumeSlider {
            x: 18 * unit; y: 174 * unit; width: 378 * unit; height: 73 * unit
            value: centre.values.length ? Number(centre.values[3].value.split(" ")[0]) : 0
            focused: centre.focusedIndex === 3; reducedMotion: centre.reducedMotion; quality: centre.quality
            unit: centre.unit
            onAdjusted: centre.selected(3)
        }
        ToggleControl {
            x: 18 * unit; y: 254 * unit; width: 378 * unit; height: 48 * unit
            label: "Mute"; icon: "mute"
            checked: centre.values.length ? centre.values[4].value.indexOf("Muted") === 0 : false
            focused: centre.focusedIndex === 4; reducedMotion: centre.reducedMotion; quality: centre.quality
            unit: centre.unit; onActivated: centre.selected(4)
        }
        Text { x: 22 * unit; y: 313 * unit; text: "SYSTEM"; color: Design.ThemeTokens.soft; font.pixelSize: 10 * unit; font.letterSpacing: 2 * unit; font.weight: Font.DemiBold }
        Repeater {
            model: [
                {title:"Screen Sharing", icon:"sharing", idx:5},
                {title:"Connected devices", icon:"devices", idx:6},
                {title:"Display & picture", icon:"display", idx:7},
                {title:"HDMI inputs", icon:"inputs", idx:8},
                {title:"Sleep timer", icon:"timer", idx:9}
            ]
            delegate: FocusSurface {
                x: 18 * unit; y: (337 + (modelData.idx - 5) * 50) * unit
                width: 378 * unit; height: 44 * unit; radius: 11 * unit
                focused: centre.focusedIndex === modelData.idx
                reducedMotion: centre.reducedMotion; quality: centre.quality
                SystemIcon { x: 12 * unit; anchors.verticalCenter: parent.verticalCenter; width: 24 * unit; height: 24 * unit; symbol: modelData.icon }
                Text { x: 48 * unit; anchors.verticalCenter: parent.verticalCenter; text: modelData.title; color: Design.ThemeTokens.text; font.pixelSize: 14 * unit }
                Text { anchors.right: parent.right; anchors.rightMargin: 12 * unit; anchors.verticalCenter: parent.verticalCenter; text: centre.values.length ? centre.values[modelData.idx].value : ""; color: Design.ThemeTokens.soft; font.pixelSize: 10 * unit; width: 105 * unit; elide: Text.ElideRight; horizontalAlignment: Text.AlignRight }
                MouseArea { anchors.fill: parent; onPressed: parent.pressed = true; onReleased: parent.pressed = false; onCanceled: parent.pressed = false; onClicked: centre.selected(modelData.idx) }
            }
        }
        Row {
            x: 18 * unit; y: 591 * unit; spacing: 8 * unit
            Repeater {
                model: [{title:"Restart", icon:"restart", idx:10}, {title:"Shut down", icon:"power", idx:11}]
                delegate: FocusSurface {
                    width: 185 * unit; height: 39 * unit; radius: 11 * unit
                    focused: centre.focusedIndex === modelData.idx
                    reducedMotion: centre.reducedMotion; quality: centre.quality
                    SystemIcon { x: 12 * unit; anchors.verticalCenter: parent.verticalCenter; width: 22 * unit; height: 22 * unit; symbol: modelData.icon }
                    Text { x: 43 * unit; anchors.verticalCenter: parent.verticalCenter; text: modelData.title; color: Design.ThemeTokens.text; font.pixelSize: 13 * unit }
                    MouseArea { anchors.fill: parent; onPressed: parent.pressed = true; onReleased: parent.pressed = false; onCanceled: parent.pressed = false; onClicked: centre.selected(modelData.idx) }
                }
            }
        }
    }
}
