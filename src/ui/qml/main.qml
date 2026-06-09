import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

ApplicationWindow {
    id: root
    visible: true
    width: 1100
    height: 750
    minimumWidth: 850
    minimumHeight: 600
    title: "Voice Cloner"
    color: "#f0f2f5"

    Connections {
        target: app
        function onVoiceCloned(voiceId, provider, model) {
            toast.show("Voice created: " + voiceId.substring(0, 32) + "...")
        }
        function onCloneError(message) {
            toast.show("Error: " + message)
        }
    }

    header: ToolBar {
        background: Rectangle { color: "#1a237e" }

        RowLayout {
            anchors.fill: parent

            Label {
                text: "Voice Cloner"
                color: "white"
                font.pixelSize: 16
                font.bold: true
                Layout.leftMargin: 12
            }

            Rectangle {
                width: 1
                height: 20
                color: "#444"
                Layout.leftMargin: 12
            }

            Label {
                text: app.isCozeMode ? "Coze" : "Qwen / DashScope"
                color: "#90caf9"
                font.pixelSize: 12
            }

            Item { Layout.fillWidth: true }

            ToolButton {
                text: "Manage Voices"
                onClicked: voiceManagerDialog.open()
                contentItem: Label {
                    text: "Manage Voices"
                    color: "white"
                    font.pixelSize: 13
                }
            }

            ToolButton {
                text: "\u2699 Settings"
                onClicked: settingsDialog.open()
                contentItem: Label {
                    text: "\u2699 Settings"
                    color: "white"
                    font.pixelSize: 13
                }
            }
        }
    }

    RowLayout {
        anchors.fill: parent
        anchors.margins: 8
        spacing: 8

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 8

            GroupBox {
                title: "Provider & Model"
                Layout.fillWidth: true
                topPadding: 20
                bottomPadding: 8

                ProviderSelector {
                    id: providerSelector
                    anchors.fill: parent
                }
            }

            GroupBox {
                title: "Audio Input"
                Layout.fillWidth: true
                topPadding: 20
                bottomPadding: 8

                AudioUploader {
                    id: audioUploader
                    anchors.fill: parent
                }
            }

            Button {
                id: cloneButton
                Layout.fillWidth: true
                Layout.preferredHeight: 40
                text: app.busy ? "Cloning..." : "Clone Voice"
                enabled: !app.busy && (config.apiKey.length > 0 || config.cozeApiKey.length > 0)
                font.pixelSize: 14
                font.bold: true
                onClicked: {
                    app.cloneVoice(
                        audioUploader.selectedFilePath,
                        providerSelector.currentModel,
                        audioUploader.preferredName,
                        audioUploader.displayName,
                        audioUploader.gender,
                        providerSelector.currentLanguage,
                        audioUploader.transcriptText
                    )
                }

                BusyIndicator {
                    anchors.right: parent.right
                    anchors.rightMargin: 12
                    anchors.verticalCenter: parent.verticalCenter
                    running: app.busy
                    visible: app.busy
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.minimumHeight: 150
                color: "#1e1e1e"
                border.color: "#333"
                border.width: 1
                radius: 4

                LogPanel {
                    anchors.fill: parent
                    anchors.margins: 1
                }
            }
        }

        Rectangle {
            Layout.preferredWidth: root.width * 0.25
            Layout.fillHeight: true
            color: "white"
            border.color: "#ddd"
            border.width: 1
            radius: 4

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 8
                spacing: 4

                RowLayout {
                    Layout.fillWidth: true

                    Label {
                        text: "Cloned Voices"
                        font.bold: true
                        font.pixelSize: 14
                        color: "#333"
                    }

                    Item { Layout.fillWidth: true }

                    Label {
                        text: app.voiceCount + " total"
                        color: "#888"
                        font.pixelSize: 12
                    }

                    Button {
                        text: "Import"
                        flat: true
                        implicitHeight: 24
                        font.pixelSize: 11
                        onClicked: importDialog.open()
                    }

                    Button {
                        text: "Export"
                        flat: true
                        implicitHeight: 24
                        font.pixelSize: 11
                        enabled: app.voiceCount > 0
                        onClicked: exportDialog.open()
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    color: "#fafafa"
                    border.color: "#eee"
                    border.width: 1
                    radius: 3

                    VoiceListView {
                        anchors.fill: parent
                        anchors.margins: 2
                    }
                }
            }
        }
    }

    ResultPopup {
        id: toast
    }

    SettingsDialog {
        id: settingsDialog
    }

    VoiceManagerDialog {
        id: voiceManagerDialog
    }

    FileDialog {
        id: importDialog
        title: "Import Voices"
        nameFilters: ["JSON files (*.json)", "All files (*)"]
        onAccepted: {
            var path = selectedFile.toString()
            if (Qt.platform.os === "windows") {
                path = path.replace(/^file:\/\/\//, "")
            } else {
                path = path.replace(/^file:\/\//, "")
            }
            app.importVoices(path)
        }
    }

    FileDialog {
        id: exportDialog
        title: "Export Voices"
        fileMode: FileDialog.SaveFile
        defaultSuffix: "json"
        nameFilters: ["JSON files (*.json)"]
        onAccepted: {
            var path = selectedFile.toString()
            if (Qt.platform.os === "windows") {
                path = path.replace(/^file:\/\/\//, "")
            } else {
                path = path.replace(/^file:\/\//, "")
            }
            app.exportVoices(path)
        }
    }
}
