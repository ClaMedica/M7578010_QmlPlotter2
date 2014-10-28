import QtQuick 2.0

Rectangle{
    id:legend
    color:"transparent"
    property var valori:[0,0,0,0]
    property var model
    property var colors
    Repeater{
        model:legend.model
        delegate:
            Rectangle{
            id:legBox
            color:"transparent"
            anchors.left: parent.left
            anchors.right:parent.right
            height: 40
            y:index*(height+1)
            Rectangle{
                id:colBox
                anchors.margins: 2
                anchors.left:parent.left
                anchors.verticalCenter: parent.verticalCenter
                height: 10
                width: 10
                color: legend.colors[index]
            }
            Text{
                id:txt
                anchors.margins: 2
                anchors.top:parent.top
                anchors.left:colBox.right
                anchors.right:parent.right
                text:modelData
                color:"white"
                font.pixelSize: 14
                font.bold: true
            }
            Text{
                id:val
                anchors.margins: 2
                anchors.bottom:parent.bottom
                anchors.left:colBox.right
                anchors.right:parent.right
                text:legend.valori[index]!=undefined?legend.valori[index]:"---"
                color:"white"
                font.pixelSize: 14
                font.bold: true
            }
        }

    }
}
