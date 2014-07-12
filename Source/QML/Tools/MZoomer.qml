import QtQuick 2.0

Rectangle {
    id:rootZoom

    property var zoomR: [0,0,10,10]
    property int xClick:0
    property int yClick:0
    property bool moving:false
    property real zoomInc:0.1

    signal clicked
    signal zoom
    signal move

    color:"transparent"

    state: "idle"

    MouseArea{
        id:zoomArea

        anchors.fill:parent

        onWheel:
        {
            var w=rootZoom.width
            var h=rootZoom.height

            switch(rootZoom.state)
            {
            case "idle":
                if(wheel.angleDelta.y>0)
                    zoomR=[zoomInc*w,zoomInc*h,(1-2*zoomInc)*w,(1-2*zoomInc)*h]
                else
                    zoomR=[-zoomInc*w,-zoomInc*h,(1+2*zoomInc)*w,(1+2*zoomInc)*h]
                break;
            case "wheeling h":

                if(wheel.angleDelta.y>0)
                    zoomR=[zoomInc,0,rootZoom.width-2*zoomInc,rootZoom.height]
                else
                    zoomR=[-zoomInc,0,rootZoom.width+2*zoomInc,rootZoom.height]
                break;
            case "wheeling v":
                if(wheel.angleDelta.y>0)
                    zoomR=[0,zoomInc,rootZoom.width,rootZoom.height-2*zoomInc]
                else
                    zoomR=[0,-zoomInc,rootZoom.width,rootZoom.height+2*zoomInc]
                break;
            }
        }

        onPressed: {
            if(rootZoom.state==="idle")
            {
                xClick=zoomArea.mouseX;
                yClick=zoomArea.mouseY;
                rootZoom.state="moving"
                timMov.start()
            }
            if(rootZoom.state==="zooming")
            {
                zoomRect.x=zoomArea.mouseX;
                zoomRect.y=zoomArea.mouseY;
            }

        }
        onClicked: {rootZoom.clicked();rootZoom.state="idle";}
        onPositionChanged: {

            if(rootZoom.state==="zooming")
            {

                var w=zoomArea.mouseX-zoomRect.x
                var h=zoomArea.mouseY-zoomRect.y
                zoomRect.width=Math.abs(w)
                zoomRect.height=Math.abs(h)

                if(w<0)
                    zoomRect.x=zoomArea.mouseX

                if(h<0)
                    zoomRect.y=zoomArea.mouseY

                zoomRect.visible=true;
            }



        }


        onReleased: {
            if(rootZoom.state==="zooming"){
                rootZoom.zoom();
                zoomRect.visible=false
                zoomR= [zoomRect.x,zoomRect.y,zoomRect.width,zoomRect.height]
            }
            if(rootZoom.state==="moving")
                timMov.stop()
            rootZoom.state="idle"
        }
    }

    states: [
        State {
            name: "zooming"
            PropertyChanges{target:zoomArea;cursorShape: Qt.CrossCursor}
        },
        State {
            name: "moving"
            PropertyChanges{target:zoomArea;cursorShape: Qt.ClosedHandCursor}
        },
        State {
            name: "wheeling h"
            PropertyChanges{target:zoomArea;cursorShape: Qt.SizeHorCursor}
        },
        State {
            name: "wheeling v"
            PropertyChanges{target:zoomArea;cursorShape: Qt.SizeVerCursor}
        },
        State {
            name: "idle"
            PropertyChanges{target:zoomArea;cursorShape: Qt.OpenHandCursor}
        }

    ]

    Timer{
        id:timMov
        interval:30
        onTriggered:
        {

            if( xClick!=zoomArea.mouseX || yClick!=zoomArea.mouseY  )
            {
                var xx=-(zoomArea.mouseX-xClick)
                var yy=-(zoomArea.mouseY-yClick)
                zoomR= [xx,yy,rootZoom.width,rootZoom.height]
                xClick=zoomArea.mouseX
                yClick=zoomArea.mouseY
            }
            timMov.start()


        }
    }
    Rectangle{
        id:zoomRect
        color:"transparent"
        border.width: 2
        border.color: "white"
        x:0
        y:0
        width:zoomR[2]
        height:zoomR[3]
        visible:false
    }
}
