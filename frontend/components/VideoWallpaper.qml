import QtQuick 2.15
import QtMultimedia
Item {
    id: video
    signal failed(string reason)
    property bool running: false
    MediaPlayer {
        id: player
        source: "qrc:/assets/wallpaper/cottage-silent.mp4"
        loops: MediaPlayer.Infinite
        videoOutput: output
        audioOutput: null
        onErrorOccurred: video.failed("Decoder error: " + errorString)
        onPlaybackStateChanged: console.info("Wallpaper playback state", playbackState)
        onPositionChanged: function(position) { if (position < 200) console.info("Wallpaper loop position", position) }
    }
    VideoOutput {
        id: output
        anchors.fill: parent
        fillMode: VideoOutput.PreserveAspectCrop
        opacity: player.duration > 0 ? Math.max(0, Math.min(1, player.position / 350, (player.duration - player.position) / 350)) : 0
    }
    onRunningChanged: {
        if (running) player.play()
        else player.pause()
    }
    Component.onDestruction: player.stop()
}
