import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtMultimedia

RowLayout {
    id: root

    property string audioUrl: ""
    property string voiceId: ""
    property string previewText: ""
    property bool _pendingPlay: false

    signal previewRequested(string voiceId, string text, string model)

    spacing: 6

    Button {
        id: previewBtn
        text: audioUrl.length > 0 ? qsTr("Play") : qsTr("Preview")
        implicitHeight: 26
        implicitWidth: 60
        enabled: audioUrl.length > 0 || !audioPlayer.playing

        onClicked: {
            if (audioUrl.length > 0) {
                if (audioPlayer.playing) {
                    audioPlayer.stop()
                } else {
                    audioPlayer.source = audioUrl
                    audioPlayer.play()
                }
            } else {
                root._pendingPlay = true
                root.previewRequested(root.voiceId, root.previewText, "")
            }
        }
    }

    BusyIndicator {
        width: 16
        height: 16
        running: audioPlayer.playing
        visible: running
    }

    Label {
        id: statusLabel
        text: {
            if (audioPlayer.playing)
                return qsTr("Playing...")
            if (audioUrl.length === 0)
                return ""
            return ""
        }
        font.pixelSize: 11
        color: "#888"
        visible: text.length > 0
    }

    MediaPlayer {
        id: audioPlayer
        audioOutput: AudioOutput { id: audioOutput }
        onPlaybackStateChanged: {
            if (playbackState === MediaPlayer.StoppedState && error !== MediaPlayer.NoError) {
                statusLabel.text = qsTr("Playback error")
            }
        }
    }

    Connections {
        target: root
        function onAudioUrlChanged() {
            if (audioPlayer.playing)
                audioPlayer.stop()
            if (root._pendingPlay && audioUrl.length > 0) {
                root._pendingPlay = false
                audioPlayer.source = audioUrl
                audioPlayer.play()
            }
        }
    }
}
