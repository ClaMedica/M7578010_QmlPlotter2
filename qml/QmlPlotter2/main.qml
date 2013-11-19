import QtQuick 2.0

Rectangle {
    width: 360
    height: 360

    Oscilloscope{
        id: scope
        anchors.fill: parent
    }

    MouseArea {
        anchors.fill: parent
        onClicked: {
            Qt.quit();
        }
    }
}
