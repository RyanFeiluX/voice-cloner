import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

Dialog {
    id: root
    title: "Settings"
    modal: true
    standardButtons: Dialog.Ok | Dialog.Cancel
    width: 500

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16

        GroupBox {
            title: "Qwen / DashScope API"
            Layout.fillWidth: true

            ColumnLayout {
                anchors.fill: parent

                RowLayout {
                    Label { text: "API Key:"; Layout.preferredWidth: 80 }
                    TextField {
                        id: qwenApiKeyField
                        Layout.fillWidth: true
                        text: config.apiKey
                        echoMode: TextInput.Password
                        placeholderText: "sk-..."
                    }
                    Button {
                        text: "Toggle"
                        onClicked: {
                            qwenApiKeyField.echoMode = qwenApiKeyField.echoMode === TextInput.Password
                                ? TextInput.Normal
                                : TextInput.Password
                        }
                    }
                }

                Label {
                    text: "Region: Beijing (China Mainland)"
                    color: "#666"
                    font.pixelSize: 11
                }

                Label {
                    text: "Base URL: https://dashscope.aliyuncs.com/api/v1"
                    color: "#666"
                    font.pixelSize: 11
                }
            }
        }

        GroupBox {
            title: "Coze API"
            Layout.fillWidth: true

            ColumnLayout {
                anchors.fill: parent

                RowLayout {
                    Label { text: "API Key:"; Layout.preferredWidth: 80 }
                    TextField {
                        id: cozeApiKeyField
                        Layout.fillWidth: true
                        text: config.cozeApiKey
                        echoMode: TextInput.Password
                        placeholderText: "pat_..."
                    }
                    Button {
                        text: "Toggle"
                        onClicked: {
                            cozeApiKeyField.echoMode = cozeApiKeyField.echoMode === TextInput.Password
                                ? TextInput.Normal
                                : TextInput.Password
                        }
                    }
                }

                Label {
                    text: "Base URL: https://api.coze.cn"
                    color: "#666"
                    font.pixelSize: 11
                }

                Label {
                    text: "Note: Coze requires an Enterprise plan for voice cloning."
                    color: "#e67e22"
                    font.pixelSize: 11
                    wrapMode: Text.WordWrap
                    Layout.fillWidth: true
                }
            }
        }

        GroupBox {
            title: "About"
            Layout.fillWidth: true

            ColumnLayout {
                anchors.fill: parent

                Label { text: "Voice Cloner v" + app.version }
                Label { text: "Qt Framework — LGPLv3 Licensed" ; color: "#666"; font.pixelSize: 11 }

                Button {
                    text: "View Qt License (LGPLv3)"
                    onClicked: Qt.openUrlExternally("https://www.gnu.org/licenses/lgpl-3.0.html")
                }
            }
        }
    }

    onAccepted: {
        config.apiKey = qwenApiKeyField.text
        config.cozeApiKey = cozeApiKeyField.text
    }
}
