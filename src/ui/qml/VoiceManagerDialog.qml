import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Dialog {
    id: root
    title: "Manage Online Voices"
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
                    voice_id: voices[i].voice_id || "",
                    target_model: voices[i].target_model || "",
                    language: voices[i].language || "",
                    gmt_create: voices[i].gmt_create || "",
                    gmt_modified: voices[i].gmt_modified || ""
                })
            }
            loadingLabel.visible = false
            emptyLabel.visible = onlineModel.count === 0
        }
        function onOnlineVoiceDeleted(deletedVoiceId, success, errorMessage) {
            if (success) {
                for (var i = 0; i < onlineModel.count; i++) {
                    if (onlineModel.get(i).voice_id === deletedVoiceId) {
                        onlineModel.remove(i)
                        break
                    }
                }
                emptyLabel.visible = onlineModel.count === 0
            } else {
                deleteErrorLabel.text = "Delete failed: " + errorMessage
                deleteErrorTimer.start()
            }
        }
    }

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
                text: "Online Voices"
                font.bold: true
                font.pixelSize: 14
                color: "#333"
            }

            Item { Layout.fillWidth: true }

            Label {
                text: onlineModel.count + " voices"
                color: "#888"
                font.pixelSize: 12
            }

            Button {
                id: refreshBtn
                text: "Refresh"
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

                delegate: Item {
                    width: listView.width
                    height: 56

                    Rectangle {
                        anchors.fill: parent
                        anchors.margins: 1
                        color: delMouse.containsMouse ? "#fce4ec" : index % 2 === 0 ? "#fff" : "#f5f5f5"
                        border.color: delMouse.containsMouse ? "#ef9a9a" : "#e0e0e0"
                        border.width: 1
                        radius: 3

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 10
                            anchors.rightMargin: 10
                            spacing: 12

                            Rectangle {
                                width: 28
                                height: 28
                                radius: 14
                                color: "#b71c1c"

                                Label {
                                    anchors.centerIn: parent
                                    text: "#" + (index + 1)
                                    color: "white"
                                    font.pixelSize: 10
                                    font.bold: true
                                }
                            }

                            Label {
                                Layout.fillWidth: true
                                text: JSON.stringify(modelData)
                                font.pixelSize: 9
                                color: "#333"
                                elide: Text.ElideRight
                            }

                            Button {
                                text: "Copy ID"
                                flat: true
                                implicitHeight: 28
                                font.pixelSize: 11
                                onClicked: {
                                    var id = modelData.voice_id || ""
                                    app.copyToClipboard(id)
                                }
                            }

                            Button {
                                text: "Delete"
                                flat: true
                                implicitHeight: 28
                                font.pixelSize: 11
                                onClicked: {
                                    confirmDialog.voiceIdToDelete = modelData.voice_id || ""
                                    confirmDialog.open()
                                }
                            }

                            MouseArea {
                                id: delMouse
                                anchors.fill: parent
                                hoverEnabled: true
                                acceptedButtons: Qt.NoButton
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
                text: "Loading online voices..."
                color: "#888"
                font.pixelSize: 13
                visible: true
            }

            Label {
                id: emptyLabel
                anchors.centerIn: parent
                text: "No online voices found."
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
        title: "Confirm Delete"
        modal: true
        anchors.centerIn: parent
        width: 350

        property string voiceIdToDelete: ""

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 16
            spacing: 12

                Label {
                    text: "Delete this online voice?"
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
                text: "This action cannot be undone."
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
