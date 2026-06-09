import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

Dialog {
    id: root
    title: "Settings"
    modal: true
    standardButtons: Dialog.Ok | Dialog.Cancel
    width: 450

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16

        GroupBox {
            title: "API Configuration"
            Layout.fillWidth: true

            ColumnLayout {
                anchors.fill: parent

                RowLayout {
                    Label { text: "API Key:"; Layout.preferredWidth: 80 }
                    TextField {
                        id: apiKeyField
                        Layout.fillWidth: true
                        text: config.apiKey
                        echoMode: TextInput.Password
                        placeholderText: "sk-..."
                    }
                    Button {
                        text: "Toggle"
                        onClicked: {
                            apiKeyField.echoMode = apiKeyField.echoMode === TextInput.Password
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
            title: "About"
            Layout.fillWidth: true

            ColumnLayout {
                anchors.fill: parent

                Label { text: "Voice Cloner v1.0.0" }
                Label { text: "Qt Framework — LGPLv3 Licensed" ; color: "#666"; font.pixelSize: 11 }

                Button {
                    text: "View Qt License (LGPLv3)"
                    onClicked: Qt.openUrlExternally("https://www.gnu.org/licenses/lgpl-3.0.html")
                }
            }
        }
    }

    onAccepted: {
        config.apiKey = apiKeyField.text
    }
}
