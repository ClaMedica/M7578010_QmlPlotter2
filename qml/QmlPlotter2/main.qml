import QtQuick 2.0

Rectangle {
    width: 360
    height: 360

    Plot2D{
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
