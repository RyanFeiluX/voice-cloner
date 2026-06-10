import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

Dialog {
    id: root
    title: qsTr("Settings")
    modal: true
    standardButtons: Dialog.Ok | Dialog.Cancel
    width: 500

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16

        GroupBox {
            title: qsTr("Qwen / DashScope API")
            Layout.fillWidth: true

            ColumnLayout {
                anchors.fill: parent

                RowLayout {
                    Label { text: qsTr("API Key:"); Layout.preferredWidth: 80 }
                    TextField {
                        id: qwenApiKeyField
                        Layout.fillWidth: true
                        text: config.apiKey
                        echoMode: TextInput.Password
                        placeholderText: qsTr("sk-...")
                    }
                    Button {
                        text: qsTr("Toggle")
                        onClicked: {
                            qwenApiKeyField.echoMode = qwenApiKeyField.echoMode === TextInput.Password
                                ? TextInput.Normal
                                : TextInput.Password
                        }
                    }
                }

                Label {
                    text: qsTr("Region: Beijing (China Mainland)")
                    color: "#666"
                    font.pixelSize: 11
                }

                Label {
                    text: qsTr("Base URL: ") + "https://dashscope.aliyuncs.com/api/v1"
                    color: "#666"
                    font.pixelSize: 11
                }
            }
        }

        GroupBox {
            title: qsTr("Coze API")
            Layout.fillWidth: true

            ColumnLayout {
                anchors.fill: parent

                RowLayout {
                    Label { text: qsTr("API Key:"); Layout.preferredWidth: 80 }
                    TextField {
                        id: cozeApiKeyField
                        Layout.fillWidth: true
                        text: config.cozeApiKey
                        echoMode: TextInput.Password
                        placeholderText: qsTr("pat_...")
                    }
                    Button {
                        text: qsTr("Toggle")
                        onClicked: {
                            cozeApiKeyField.echoMode = cozeApiKeyField.echoMode === TextInput.Password
                                ? TextInput.Normal
                                : TextInput.Password
                        }
                    }
                }

                Label {
                    text: qsTr("Base URL: ") + "https://api.coze.cn"
                    color: "#666"
                    font.pixelSize: 11
                }

                Label {
                    text: qsTr("Note: Coze requires an Enterprise plan for voice cloning.")
                    color: "#e67e22"
                    font.pixelSize: 11
                    wrapMode: Text.WordWrap
                    Layout.fillWidth: true
                }
            }
        }

        GroupBox {
            title: qsTr("Language")
            Layout.fillWidth: true

            RowLayout {
                anchors.fill: parent

                Label { text: qsTr("UI Language:"); Layout.preferredWidth: 80 }
                ComboBox {
                    id: uiLangCombo
                    model: ["English", "中文"]
                    currentIndex: config.uiLanguage === "zh" ? 1 : 0
                    onCurrentIndexChanged: app.loadTranslation(currentIndex === 1 ? "zh" : "en")
                }
            }
        }

        GroupBox {
            title: qsTr("About")
            Layout.fillWidth: true

            ColumnLayout {
                anchors.fill: parent

                Label { text: qsTr("Voice Cloner v") + app.version }
                Label { text: qsTr("Qt Framework — LGPLv3 Licensed") ; color: "#666"; font.pixelSize: 11 }

                Button {
                    text: qsTr("View Qt License (LGPLv3)")
                    onClicked: Qt.openUrlExternally("https://www.gnu.org/licenses/lgpl-3.0.html")
                }
            }
        }
    }

    onAccepted: {
        config.apiKey = qwenApiKeyField.text
        config.cozeApiKey = cozeApiKeyField.text
        config.uiLanguage = uiLangCombo.currentIndex === 1 ? "zh" : "en"
    }
}
