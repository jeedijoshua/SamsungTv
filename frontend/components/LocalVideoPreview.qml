import QtQuick 2.15
import QtMultimedia

VideoOutput {
    id: output
    fillMode: VideoOutput.PreserveAspectFit
    Component.onCompleted: mediaService.attachVideoOutput(output)
    Component.onDestruction: mediaService.attachVideoOutput(null)
}
