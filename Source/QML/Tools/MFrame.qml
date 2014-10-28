import QtQuick 2.3
import MPlotModule 1.0

Rectangle{
    property Rectangle rec
    property var modello
    property real vMinX
    property real vMaxX
    property real vMinY
    property real vMaxY
    property real xMin:modF.xMin
    property real xMax:modF.xMax
    property real yMin:modF.yMin
    property real yMax:modF.yMax
    property var fullCode:[modF.family,modF.tag,modF.code]
    property var zoomMe
    signal modifyMe

    id:rootFrame
    Rectangle{
        id:sizeRec
        rotation:90
        anchors.centerIn: parent
        height:parent.width
        width:parent.height
        radius: 10
        opacity:0
        Behavior on opacity {NumberAnimation { duration: 200 }}
        gradient: Gradient {
                GradientStop { position: 0.0; color: "transparent" }
                GradientStop { position: 1-(20/rootFrame.width); color: "transparent" }
                GradientStop { position: 1.0; color: "white" }
            }
    }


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

    //Behavior on opacity {NumberAnimation { duration: 1000 }}
    focus:true

    color:"transparent"

    height:rec.height*(modF.yMax-modF.yMin)/(vMaxY-vMinY)
    width:rec.width*(modF.xMax-modF.xMin)/(vMaxX-vMinX)
    x:rec.width*(modF.xMin-vMinX)/(vMaxX-vMinX)
    y:rec.height*(vMaxY-modF.yMax)/(vMaxY-vMinY)
    //---------------------------------------------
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
        anchors.left:leftMove.right
        anchors.right: rightMove.left
        anchors.top:parent.top
        anchors.bottom: parent.bottom
        onClicked: sfondo.opacity=1
        onExited: sfondo.opacity=0
        propagateComposedEvents: true
        hoverEnabled: true
        onDoubleClicked: zoomMe=[modF.xMin,modF.xMax,modF.yMin,modF.yMax]
    }
    MouseArea{
        id:leftMove
        property string stato:"idle"
        property real posX:0
        width: 5
        anchors.left:parent.left
        anchors.top:parent.top
        anchors.bottom: parent.bottom
        cursorShape: Qt.SizeHorCursor
        onPressed: {stato="sizing";posX=mouseX;timRes.start()}
        onReleased:{stato="idle";timRes.stop();rootFrame.modifyMe()}
        onPositionChanged: {if(stato==="sizing")timRes.start()}
        hoverEnabled: true
        onEntered:{sizeRec.rotation=90;sizeRec.opacity=1}
        onExited:{sizeRec.opacity=0}
        enabled: modF.resizeable
    }
    MouseArea{
        id:rightMove
        property string stato:"idle"
        property real posX:0
        width: 5
        anchors.right:parent.right
        anchors.top:parent.top
        anchors.bottom: parent.bottom
        cursorShape: Qt.SizeHorCursor
        onPressed: {stato="sizing";posX=mouseX;timRes.start()}
        onReleased:{stato="idle";timRes.stop();rootFrame.modifyMe()}
        onEntered:{sizeRec.rotation=270;sizeRec.opacity=1}
        onExited:{sizeRec.opacity=0}
        onPositionChanged: {if(stato==="sizing")timRes.start()}
        hoverEnabled: true
        enabled: modF.resizeable
    }

    Timer{id:timRes
        interval:50
        onTriggered: {

            if(leftMove.stato==="sizing")
            {
                var dist=leftMove.mouseX
                var perc=dist/rec.width
                var step=(vMaxX-vMinX)*perc
                modF.xMin+=step
            }

            if(rightMove.stato==="sizing")
            {
                dist=rightMove.mouseX
                perc=dist/rec.width
                step=(vMaxX-vMinX)*perc
                modF.xMax+=step
            }

        }

    }

    radius:10
    border.width: 2
    border.color: modF.color
    clip:true
}
