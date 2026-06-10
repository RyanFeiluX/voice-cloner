import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ListView {
    id: root
    clip: true
    model: app.voices
    spacing: 2

    Connections {
        target: app
        function onPreviewReady(url) {
            if (root._pendingPreviewIndex >= 0 && root._pendingPreviewIndex < root.count) {
                var item = root.model[root._pendingPreviewIndex]
                if (item) {
                    root.model[root._pendingPreviewIndex].previewAudioUrl = url
                }
            }
            root._pendingPreviewIndex = -1
        }
    }

    property int _pendingPreviewIndex: -1

    delegate: Rectangle {
        width: root.width
        height: 64

        color: mouseArea.containsMouse ? "#e3f2fd"
             : index % 2 === 0 ? "#ffffff" : "#f5f5f5"
        border.color: mouseArea.containsMouse ? "#90caf9" : "#e0e0e0"
        border.width: 1
        radius: 3

        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 10
            anchors.rightMargin: 10
            spacing: 12

            Rectangle {
                width: 32
                height: 32
                radius: 16
                color: "#1a237e"

                Label {
                    anchors.centerIn: parent
                    text: qsTr("#") + (index + 1)
                    color: "white"
                    font.pixelSize: 11
                    font.bold: true
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 1

                Label {
                    text: (modelData.displayName || qsTr("Voice #") + (index + 1)) + (modelData.gender ? " (" + modelData.gender + ")" : "")
                    font.pixelSize: 13
                    font.bold: true
                    color: "#333"
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }

                Label {
                    text: modelData.model || qsTr("Unknown model")
                    font.pixelSize: 10
                    color: "#666"
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }

                Label {
                    text: modelData.voiceId ? modelData.voiceId.substring(0, 24) + "..." : ""
                    font.pixelSize: 9
                    color: "#999"
                    font.family: "Consolas"
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }
            }

            VoicePreview {
                audioUrl: modelData.previewAudioUrl || ""
                voiceId: modelData.voiceId || ""
                onPreviewRequested: {
                    root._pendingPreviewIndex = index
                    app.previewVoice(voiceId, "", modelData.model || "")
                }
            }

            Menu {
                id: itemMenu

                MenuItem {
                    text: qsTr("Copy Voice ID")
                    onTriggered: app.copyToClipboard(modelData.voiceId)
                }

                MenuSeparator {}

                MenuItem {
                    text: qsTr("Delete")
                    onTriggered: app.removeVoice(index)
                }
            }
        }

        MouseArea {
            id: mouseArea
            anchors.fill: parent
            hoverEnabled: true
            acceptedButtons: Qt.RightButton
            onClicked: function(mouse) {
                if (mouse.button === Qt.RightButton)
                    itemMenu.popup()
            }
        }
    }

    Label {
        anchors.centerIn: parent
        text: qsTr("No cloned voices yet.\nSelect audio and click Clone Voice.")
        color: "#bbb"
        horizontalAlignment: Text.AlignHCenter
        font.pixelSize: 13
        visible: root.count === 0
    }
}
