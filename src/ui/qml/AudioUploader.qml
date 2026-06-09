import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

ColumnLayout {
    id: root

    property string selectedFilePath: ""
    property alias preferredName: nameField.text

    RowLayout {
        Layout.fillWidth: true

        Label {
            id: filePathLabel
            text: root.selectedFilePath ? root.selectedFilePath.split("/").pop() : "No file selected"
            elide: Text.ElideMiddle
            Layout.fillWidth: true
            color: "#666"
        }

        Button {
            text: "Browse..."
            onClicked: fileDialog.open()
        }
    }

    RowLayout {
        Layout.fillWidth: true

        Label { text: "Preferred Name:" }

        TextField {
            id: nameField
            Layout.fillWidth: true
            placeholderText: "e.g. guanyu"
            text: "myvoice"
            validator: RegularExpressionValidator { regularExpression: /^[a-zA-Z0-9_]{1,16}$/ }
        }
    }

    Label {
        id: audioInfo
        text: root.selectedFilePath ? "Selected: " + root.selectedFilePath.split("/").pop() : ""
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
        title: "Select Audio File"
        nameFilters: ["Audio files (*.wav *.mp3 *.m4a)", "All files (*)"]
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
