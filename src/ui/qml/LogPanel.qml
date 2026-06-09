import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root
    color: "#1e1e1e"
    border.color: "#333"
    border.width: 1

    property alias model: listView.model

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 4
        spacing: 4

        RowLayout {
            Layout.fillWidth: true

            Label {
                text: "Log"
                color: "#aaa"
                font.bold: true
                font.pixelSize: 12
            }

            Item { Layout.fillWidth: true }

            Label {
                text: app.logModel.count + " entries"
                color: "#666"
                font.pixelSize: 11
            }

            Button {
                text: "Clear"
                flat: true
                implicitHeight: 24
                onClicked: app.logModel.clear()
            }
        }

        ListView {
            id: listView
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            model: app.logModel

            onCountChanged: {
                positionViewAtEnd()
            }

            delegate: Rectangle {
                width: listView.width
                height: logText.implicitHeight + 8
                color: model.level === "ERROR" ? "#3a1515"
                     : model.level === "WARN"  ? "#3a3015"
                     : model.level === "SEND"  ? "#15253a"
                     : model.level === "RECV"  ? "#1a2a1a"
                     : model.level === "OK"    ? "#153a1a"
                     : "transparent"

                TextEdit {
                    id: logText
                    anchors.fill: parent
                    anchors.leftMargin: 6
                    anchors.rightMargin: 6
                    anchors.topMargin: 3
                    anchors.bottomMargin: 3
                    readOnly: true
                    selectByMouse: true
                    color: "#ccc"
                    font.family: "Consolas"
                    font.pixelSize: 11
                    wrapMode: TextEdit.Wrap
                    text: {
                        var levelColor = model.level === "ERROR" ? "[ERR] "
                                      : model.level === "WARN"  ? "[WRN] "
                                      : model.level === "SEND"  ? "[>>>] "
                                      : model.level === "RECV"  ? "[<<<] "
                                      : model.level === "OK"    ? "[ OK] "
                                      : "[---] "
                        return model.timestamp + " " + levelColor + "[" + model.category + "] " + model.message
                    }
                    selectedTextColor: "#ffffff"
                    selectionColor: "#4466aa"
                }
            }

            ScrollBar.vertical: ScrollBar {
                policy: ScrollBar.AsNeeded
            }
        }
    }
}
