import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ColumnLayout {
    id: root

    property string voiceId: ""
    property string provider: ""
    property string model: ""
    property string status: ""

    visible: voiceId.length > 0

    Rectangle {
        Layout.fillWidth: true
        Layout.preferredHeight: contentCol.implicitHeight + 24
        color: "#ecfdf5"
        border.color: "#27ae60"
        border.width: 1
        radius: 6

        ColumnLayout {
            id: contentCol
            anchors.fill: parent
            anchors.margins: 12

            Label {
                text: "Voice Created Successfully"
                font.bold: true
                font.pixelSize: 14
                color: "#27ae60"
            }

            Label {
                text: "Voice ID:"
                font.bold: true
                color: "#333"
            }
            TextField {
                Layout.fillWidth: true
                text: root.voiceId
                readOnly: true
                background: Rectangle { color: "#f0f0f0"; radius: 4 }
            }

            RowLayout {
                Label {
                    text: "Provider: " + root.provider
                    color: "#555"
                }
                Label {
                    text: "Model: " + root.model
                    color: "#555"
                }
            }

            RowLayout {
                Item { Layout.fillWidth: true }
                Button {
                    text: "Copy Voice ID"
                    onClicked: {
                        app.copyToClipboard(root.voiceId)
                        copyLabel.visible = true
                        copyTimer.start()
                    }
                }
                Label {
                    id: copyLabel
                    text: "Copied!"
                    color: "#27ae60"
                    font.pixelSize: 12
                    visible: false
                }
                Timer {
                    id: copyTimer
                    interval: 2000
                    onTriggered: copyLabel.visible = false
                }
            }
        }
    }
}
