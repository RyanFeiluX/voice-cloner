import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

ColumnLayout {
    id: root

    property string selectedFilePath: ""
    property string audioUrl: ""
    property alias preferredName: nameField.text
    property alias displayName: displayNameField.text
    property alias gender: genderCombo.currentText
    property alias transcriptText: textField.text

    property bool isUrlMode: app.isCosyVoiceMode

    RowLayout {
        Layout.fillWidth: true
        visible: !root.isUrlMode

        Label {
            id: filePathLabel
            text: root.selectedFilePath ? root.selectedFilePath.split("/").pop() : qsTr("No file selected")
            elide: Text.ElideMiddle
            Layout.fillWidth: true
            color: "#666"
        }

        Button {
            text: qsTr("Browse...")
            onClicked: fileDialog.open()
        }
    }

    RowLayout {
        Layout.fillWidth: true
        visible: root.isUrlMode
        spacing: 8

        Label {
            text: qsTr("Audio URL:")
            Layout.preferredWidth: 80
        }

        TextField {
            id: urlField
            Layout.fillWidth: true
            placeholderText: qsTr("https://example.com/audio.wav")
            onTextChanged: root.audioUrl = text
        }
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: 8

        Label { text: qsTr("Preferred Name:") }

        TextField {
            id: nameField
            Layout.fillWidth: true
            placeholderText: qsTr("e.g. guanyu")
            text: "myvoice"
            validator: RegularExpressionValidator { regularExpression: /^[a-zA-Z0-9_]{1,16}$/ }
        }

        Rectangle {
            width: 1
            Layout.fillHeight: true
            color: "#ccc"
        }

        Label { text: qsTr("Display Name:") }

        TextField {
            id: displayNameField
            Layout.fillWidth: true
            placeholderText: qsTr("e.g. Guan Yu Voice")
            text: "myvoice"
        }

        Rectangle {
            width: 1
            Layout.fillHeight: true
            color: "#ccc"
        }

        Label { text: qsTr("Gender:") }

        ComboBox {
            id: genderCombo
            Layout.preferredWidth: 100
            model: [qsTr("Male"), qsTr("Female"), qsTr("Other")]
            currentIndex: 0
        }
    }

    RowLayout {
        Layout.fillWidth: true
        visible: app.isCozeMode
        spacing: 8

        Label {
            text: qsTr("Transcript:")
            Layout.preferredWidth: 80
        }

        TextField {
            id: textField
            Layout.fillWidth: true
            placeholderText: qsTr("Optional: text spoken in the audio (for validation)")
        }
    }

    Label {
        id: audioInfo
        text: {
            if (root.isUrlMode)
                return root.audioUrl ? qsTr("URL: ") + root.audioUrl : ""
            return root.selectedFilePath ? qsTr("Selected: ") + root.selectedFilePath.split("/").pop() : ""
        }
        color: "#27ae60"
        visible: text.length > 0
    }

    Label {
        id: audioError
        text: ""
        color: "#e74c3c"
        visible: text.length > 0
    }

    FileDialog {
        id: fileDialog
        title: qsTr("Select Audio or Video File")
        nameFilters: [
            qsTr("Audio & Video files (*.wav *.mp3 *.m4a *.ogg *.aac *.pcm *.flac *.mp4 *.mkv *.avi *.mov *.flv *.webm *.wmv *.m4v *.3gp)"),
            qsTr("Audio files (*.wav *.mp3 *.m4a *.ogg *.aac *.pcm *.flac)"),
            qsTr("Video files (*.mp4 *.mkv *.avi *.mov *.flv *.webm *.wmv *.m4v *.3gp)"),
            qsTr("All files (*)")
        ]
        onAccepted: {
            var path = selectedFile.toString()
            if (Qt.platform.os === "windows") {
                path = path.replace(/^file:\/\/\//, "")
            } else {
                path = path.replace(/^file:\/\//, "")
            }
            root.selectedFilePath = path
            audioError.text = ""
        }
    }
}
