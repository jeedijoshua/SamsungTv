import QtQuick 2.15
import "." as Design

Item {
    id: transition
    property string route: ""
    property bool reducedMotion: false
    property int quality: 1
    default property alias content: body.data
    anchors.fill: parent
    onRouteChanged: enter.restart()
    Item { id: body; anchors.fill: parent }
    ParallelAnimation {
        id: enter
        NumberAnimation { target: body; property: "opacity"; from: 0.55; to: 1; duration: Design.MotionTokens.duration(Design.MotionTokens.page, transition.reducedMotion, transition.quality); easing.type: Design.MotionTokens.easing }
        NumberAnimation { target: body; property: "scale"; from: 0.985; to: 1; duration: Design.MotionTokens.duration(Design.MotionTokens.page, transition.reducedMotion, transition.quality); easing.type: Design.MotionTokens.easing }
    }
}
