import QtQuick 2.0
import MPlotModule 1.0

Rectangle{
    property Rectangle rec
    property var modello
    property real vMinX
    property real vMaxX
    property real vMinY
    property real vMaxY
    property var zoomMe
    id:rootWindow

    onModelloChanged:
    {
        //questo modello carica una stringa composta dalla role e poi dal valore
        //console.log("modello marker",rootCursor.number,"=",modello)
        if(modello.length%2===0 && modello.length>=2)
        {
            for(var i=0;i<modello.length;i+=2)
                modF.setProperty(modello[i],modello[i+1])
        }

        //console.log(x,y,width,height,rec.height)
        //console.log("I'm cursor n°",number,modM.number)
    }

    FrameModel{id:modF}
    opacity:0
    Behavior on opacity {NumberAnimation { duration: 1000 }}
    focus:true

    color:"transparent"
    height:rec.height*(modF.yMax-modF.yMin)/(vMaxY-vMinY)
    width:rec.width*(modF.xMax-modF.xMin)/(vMaxX-vMinX)
    x:rec.width*(modF.xMin-vMinX)/(vMaxX-vMinX)
    y:rec.height*(vMaxY-modF.yMax)/(vMaxY-vMinY)
    Rectangle{
        id:sfondo
        color:Qt.rgba(0.2,0.2,0.2,0.5)
        anchors.top:parent.top
        width:parent.width
        height:parent.height
        opacity: 0
        radius:10
        Behavior on opacity {NumberAnimation { duration: 300 }}

        Text{
            anchors.centerIn: parent
            height:parent.height-10
            width:parent.width-10
            text:modF.popUp
            color:"white"
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
        clip:true
    }
    MouseArea{
        anchors.fill:parent
        onEntered: sfondo.opacity=1
        onExited: sfondo.opacity=0
        propagateComposedEvents: true
        hoverEnabled: true
        onDoubleClicked: zoomMe=[modF.xMin,modF.xMax,modF.yMin,modF.yMax]
    }
    radius:10
    border.width: 2
    border.color: modF.color
    clip:true
}
