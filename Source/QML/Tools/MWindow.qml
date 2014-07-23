import QtQuick 2.0
import "../../Plot/Models"
Rectangle{
    property Rectangle frame
    property real vMinX
    property real vMaxX
    property real vMinY
    property real vMaxY
    id:rootWindow

    WindowModel{id:modW}
    focus:true
    color:"transparent"
    height:frame.height*(modW.yMax-modW.yMin)/(vMaxY-vMinY)
    width:frame.width*(modW.xMax-modW.xMin)/(vMaxX-vMinX)
    x:frame.width*modW.xMin/(vMaxX-vMinX)
    y:frame.height*(vMaxY-modW.yMax)/(vMaxY-vMinY)
    Rectangle{
        id:sfondo
        color:Qt.rgba(0.2,0.2,0.2,0.5)
        anchors.top:parent.top
        width:parent.width
        height:0
        radius:10
        Behavior on height {NumberAnimation { duration: 300 }}

        Text{
            anchors.centerIn: parent
            height:parent.height-10
            width:parent.width-10
            text:modW.popUp
            color:"white"
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
        clip:true
    }
    MouseArea{
        anchors.fill:parent
        onEntered: sfondo.height=parent.height
        onExited: sfondo.height=0
        propagateComposedEvents: true
    }
    radius:10
    border.width: 2
    border.color: "red"
    clip:true
}
