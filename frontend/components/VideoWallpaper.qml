import QtQuick 2.15
import QtMultimedia
Item {
    id: video
    signal failed()
    MediaPlayer {
        id: player
        source: "qrc:/assets/wallpaper/cottage-silent.mp4"
        loops: MediaPlayer.Infinite
        videoOutput: output
        audioOutput: null
        Component.onCompleted: play()
        onErrorOccurred: { console.warn("Wallpaper decoder failed; using static fallback"); video.failed() }
        onPlaybackStateChanged: console.info("Wallpaper playback state", playbackState)
        onPositionChanged: function(position) { if (position < 200) console.info("Wallpaper loop position", position) }
    }
    VideoOutput {
        id: output
        anchors.fill: parent
        fillMode: VideoOutput.PreserveAspectCrop
        opacity: player.duration > 0 ? Math.max(0, Math.min(1, player.position / 350, (player.duration - player.position) / 350)) : 0
    }
    Component.onDestruction: player.stop()
}
