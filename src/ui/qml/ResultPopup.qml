import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Popup {
    id: root
    property string message: ""

    anchors.centerIn: parent
    width: 400
    height: 60
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

    function show(msg) {
        message = msg
        open()
        closeTimer.start()
    }

    Timer {
        id: closeTimer
        interval: 4000
        onTriggered: root.close()
    }

    background: Rectangle {
        color: "#2c3e50"
        radius: 8
    }

    contentItem: Label {
        text: root.message
        color: "white"
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        wrapMode: Text.Wrap
    }
}
