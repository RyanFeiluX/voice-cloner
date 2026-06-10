import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Dialog {
    id: root
    title: qsTr("Manage Online Voices")
    modal: true
    width: 600
    height: 500
    standardButtons: Dialog.Close

    onOpened: refreshBtn.clicked()

    Connections {
        target: app
        function onOnlineVoiceListReceived(voices) {
            onlineModel.clear()
            for (var i = 0; i < voices.length; i++) {
                onlineModel.append({
                    voiceId: voices[i].voice_id || "",
                    targetModel: voices[i].target_model || "",
                    lang: voices[i].language || "",
                    createTime: voices[i].gmt_create || "",
                    modifiedTime: voices[i].gmt_modified || "",
                    previewAudioUrl: ""
                })
            }
            loadingLabel.visible = false
            emptyLabel.visible = onlineModel.count === 0
        }
        function onOnlineVoiceDeleted(deletedVoiceId, success, errorMessage) {
            if (success) {
                for (var i = 0; i < onlineModel.count; i++) {
                    if (onlineModel.get(i).voiceId === deletedVoiceId) {
                        onlineModel.remove(i)
                        break
                    }
                }
                emptyLabel.visible = onlineModel.count === 0
            } else {
                deleteErrorLabel.text = qsTr("Delete failed: ") + errorMessage
                deleteErrorTimer.start()
            }
        }
        function onPreviewReady(url) {
            if (root._pendingPreviewIndex >= 0 && root._pendingPreviewIndex < onlineModel.count) {
                onlineModel.setProperty(root._pendingPreviewIndex, "previewAudioUrl", url)
            }
            root._pendingPreviewIndex = -1
        }
    }

    property int _pendingPreviewIndex: -1

    ListModel {
        id: onlineModel
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 8

        RowLayout {
            Layout.fillWidth: true

            Label {
                text: qsTr("Online Voices")
                font.bold: true
                font.pixelSize: 14
                color: "#333"
            }

            Item { Layout.fillWidth: true }

            Label {
                text: onlineModel.count + qsTr(" voices")
                color: "#888"
                font.pixelSize: 12
            }

            Button {
                id: refreshBtn
                text: qsTr("Refresh")
                flat: true
                implicitHeight: 28
                onClicked: {
                    loadingLabel.visible = true
                    emptyLabel.visible = false
                    onlineModel.clear()
                    app.listOnlineVoices()
                }
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "#fafafa"
            border.color: "#ddd"
            border.width: 1
            radius: 4

            ListView {
                id: listView
                anchors.fill: parent
                anchors.margins: 4
                clip: true
                model: onlineModel
                spacing: 2

                delegate: Rectangle {
                    width: listView.width
                    height: 48
                    color: index % 2 === 0 ? "#fff" : "#f5f5f5"
                    border.color: "#eee"
                    border.width: 1

                    Column {
                        anchors.fill: parent
                        anchors.margins: 6
                        anchors.leftMargin: 8
                        spacing: 2

                        Row {
                            spacing: 6
                            width: parent.width

                            Text {
                                width: 22
                                text: qsTr("#") + (index + 1)
                                font.pixelSize: 10
                                font.bold: true
                                color: "#b71c1c"
                            }

                            Text {
                                width: parent.width - 130
                                text: voiceId || ""
                                font.pixelSize: 11
                                font.family: "Consolas"
                                font.bold: true
                                color: "#333"
                                elide: Text.ElideRight
                                clip: true
                            }
                        }

                        Row {
                            spacing: 6
                            width: parent.width

                            Item { width: 22; height: 1 }

                            Text {
                                text: targetModel || ""
                                font.pixelSize: 10
                                color: "#555"
                                elide: Text.ElideRight
                                width: parent.width * 0.38
                                clip: true
                            }

                            Text {
                                text: lang ? lang.toUpperCase() : ""
                                font.pixelSize: 10
                                font.bold: true
                                color: "#1976d2"
                            }

                            Text {
                                text: createTime || ""
                                font.pixelSize: 10
                                color: "#888"
                            }

                            Item { width: 12; height: 1 }

                            Text {
                                text: qsTr("Copy")
                                font.pixelSize: 10
                                color: "#1976d2"

                                MouseArea {
                                    anchors.fill: parent
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: app.copyToClipboard(voiceId)
                                }
                            }

                            VoicePreview {
                                audioUrl: modelData.previewAudioUrl || ""
                                voiceId: modelData.voiceId || ""
                                onPreviewRequested: {
                                    root._pendingPreviewIndex = index
                                    app.previewVoice(voiceId, "", modelData.targetModel || "")
                                }
                            }

                            Text {
                                text: qsTr("Delete")
                                font.pixelSize: 10
                                color: "#e74c3c"

                                MouseArea {
                                    anchors.fill: parent
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: {
                                        confirmDialog.voiceIdToDelete = voiceId
                                        confirmDialog.open()
                                    }
                                }
                            }
                        }
                    }
                }

                ScrollBar.vertical: ScrollBar {
                    policy: ScrollBar.AsNeeded
                }
            }

            Label {
                id: loadingLabel
                anchors.centerIn: parent
                text: qsTr("Loading online voices...")
                color: "#888"
                font.pixelSize: 13
                visible: true
            }

            Label {
                id: emptyLabel
                anchors.centerIn: parent
                text: qsTr("No online voices found.")
                color: "#bbb"
                font.pixelSize: 13
                visible: false
            }
        }

        Label {
            id: deleteErrorLabel
            Layout.fillWidth: true
            color: "#e74c3c"
            font.pixelSize: 11
            wrapMode: Text.Wrap
            visible: text.length > 0

            Timer {
                id: deleteErrorTimer
                interval: 5000
                onTriggered: deleteErrorLabel.text = ""
            }
        }
    }

    Dialog {
        id: confirmDialog
        title: qsTr("Confirm Delete")
        modal: true
        anchors.centerIn: parent
        width: 350

        property string voiceIdToDelete: ""

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 16
            spacing: 12

                Label {
                    text: qsTr("Delete this online voice?")
                    font.pixelSize: 13
                    wrapMode: Text.Wrap
                    Layout.fillWidth: true
                }

                Label {
                    text: confirmDialog.voiceIdToDelete
                    font.family: "Consolas"
                    font.pixelSize: 11
                    color: "#e74c3c"
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                }

            Label {
                text: qsTr("This action cannot be undone.")
                color: "#888"
                font.pixelSize: 11
            }
        }

        standardButtons: Dialog.Yes | Dialog.No

        onAccepted: {
            app.deleteOnlineVoice(confirmDialog.voiceIdToDelete)
        }
    }
}
