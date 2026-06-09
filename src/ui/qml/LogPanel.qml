import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root
    color: "#1e1e1e"
    border.color: "#333"
    border.width: 1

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

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "#1e1e1e"
            border.color: "#333"
            border.width: 1
            radius: 2

            Flickable {
                id: flickable
                anchors.fill: parent
                anchors.margins: 4
                contentWidth: width
                contentHeight: logText.implicitHeight
                clip: true
                flickableDirection: Flickable.VerticalFlick

                function ensureVisible(r) {
                    if (contentX >= r.x)
                        contentX = r.x
                    else if (contentX + width <= r.x + r.width)
                        contentX = r.x + r.width - width
                    if (contentY >= r.y)
                        contentY = r.y
                    else if (contentY + height <= r.y + r.height)
                        contentY = r.y + r.height - height
                }

                TextEdit {
                    id: logText
                    width: flickable.width
                    readOnly: true
                    selectByMouse: true
                    color: "#ccc"
                    font.family: "Consolas"
                    font.pixelSize: 11
                    wrapMode: TextEdit.Wrap
                    text: app.logModel.fullText
                    selectedTextColor: "#ffffff"
                    selectionColor: "#4466aa"
                    onCursorRectangleChanged: flickable.ensureVisible(cursorRectangle)
                }
            }

            ScrollBar.vertical: ScrollBar {
                policy: ScrollBar.AsNeeded
            }
        }
    }
}
