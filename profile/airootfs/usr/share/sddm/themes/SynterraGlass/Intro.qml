import QtQuick
import QtQuick.Controls.Basic
import QtMultimedia

Rectangle {
    id: intro; objectName: "introScene"
    color: "black"; focus: true
    property url movie
    property bool ended: false
    signal finished(bool remember)
    function end(remember) {
        if (ended) return
        ended = true; startup.stop(); watchdog.stop(); player.stop()
        // Defer unloading this component until the media callback returns.
        Qt.callLater(function() { intro.finished(remember) })
    }
    function start() { startup.start(); watchdog.start(); player.play() }
    Keys.onPressed: function(event) {
        if (event.key === Qt.Key_Escape || event.key === Qt.Key_Space) { event.accepted = true; end(true) }
    }
    MediaDevices { id: devices }
    AudioOutput { id: audio; volume: 0.65 }
    MediaPlayer {
        id: player; objectName: "introMedia"
        source: intro.movie
        videoOutput: video
        // The greeter can have no audio session. Never wait for a missing device.
        audioOutput: devices.audioOutputs.length > 0 ? audio : null
        onPlaybackStateChanged: if (playbackState === MediaPlayer.PlayingState) startup.stop()
        onMediaStatusChanged: if (mediaStatus === MediaPlayer.EndOfMedia) intro.end(true)
        onErrorOccurred: function(error, errorString) { console.warn("Synterra intro:", errorString); intro.end(false) }
    }
    VideoOutput { id: video; anchors.fill: parent; fillMode: VideoOutput.PreserveAspectFit }
    Timer { id: startup; interval: 15000; onTriggered: intro.end(false) }
    Timer { id: watchdog; interval: 75000; onTriggered: intro.end(false) }
    Label { anchors.left: parent.left; anchors.bottom: parent.bottom; anchors.margins: 28; text: qsTr("Esc or Space to skip"); color: "#d8cce8" }
    Button {
        objectName: "skipIntro"; anchors.right: parent.right; anchors.bottom: parent.bottom; anchors.margins: 24
        text: qsTr("Skip intro"); onClicked: intro.end(true)
        palette.buttonText: "#f4ebff"
        background: Rectangle { radius: 8; color: "#241631"; border.color: "#806397" }
    }
}
