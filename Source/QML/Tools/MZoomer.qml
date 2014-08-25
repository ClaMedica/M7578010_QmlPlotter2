import QtQuick 2.0

Rectangle {
    id:rootZoom

    property var zoomR
    property real xMax
    property real xMin
    property real yMax
    property real yMin
    property real xAbsoluteMax: 10
    property real xAbsoluteMin: 0
    property real yAbsoluteMax: 1
    property real yAbsoluteMin: -1
    property int xClick:0
    property int yClick:0
    property bool moving:false
    property real zoomInc:0.1
    property real dur:300

    signal clicked
    signal zoom
    signal move

    color:"transparent"

    state: "idle"



    Behavior on xMax{NumberAnimation{duration:dur}}
    Behavior on xMin{NumberAnimation{duration:dur}}
    Behavior on yMax{NumberAnimation{duration:dur}}
    Behavior on yMin{NumberAnimation{duration:dur}}

    function setZoom(z){

        xMin=z[0]
        xMax=z[1]
        yMin=z[2]
        yMax=z[3]

        checkLimits()

    }


    function checkLimits()
    {
        if(xMin<xAbsoluteMin)
            xMin=xAbsoluteMin
        if(xMax>xAbsoluteMax)
            xMax=xAbsoluteMax
        if(yMin<yAbsoluteMin)
            yMin=yAbsoluteMin
        if(yMax>yAbsoluteMax)
            yMax=yAbsoluteMax
    }

    function restore()
    {
        xMin=xAbsoluteMin
        xMax=xAbsoluteMax
        yMin=yAbsoluteMin
        yMax=yAbsoluteMax
    }


    MouseArea{
        id:zoomArea

        anchors.fill:parent
        hoverEnabled: true
        onWheel:
        {
            var incX=Math.abs(xMax-xMin)*zoomInc
            var incY=Math.abs(yMax-yMin)*zoomInc
            var percX=mouseX/rootZoom.width
            var percY=mouseY/rootZoom.height

            switch(rootZoom.state)
            {
            case "idle":
                if(wheel.angleDelta.y>0)
                {
                    xMin+=2*percX*incX
                    xMax-=2*(1-percX)*incX
                    yMin+=2*(1-percY)*incY
                    yMax-=2*percY*incY
                }
                else
                {
                    xMin-=2*percX*incX
                    xMax+=2*(1-percX)*incX
                    yMin-=2*(1-percY)*incY
                    yMax+=2*percY*incY
                }

                break;
            case "wheeling h":
                if(wheel.angleDelta.y>0)
                {
                    xMin+=2*percX*incX
                    xMax-=2*(1-percX)*incX
                }
                else
                {
                    xMin-=2*percX*incX
                    xMax+=2*(1-percX)*incX
                }
                break;
            case "wheeling v":
                if(wheel.angleDelta.y>0)
                {
                    yMin+=2*(1-percY)*incY
                    yMax-=2*percY*incY
                }
                else
                {
                    yMin-=2*(1-percY)*incY
                    yMax+=2*percY*incY
                }
                break;
            }
            checkLimits()

        }

        onPressed: {
            if(rootZoom.state==="idle")
            {
                xClick=zoomArea.mouseX;
                yClick=zoomArea.mouseY;
                rootZoom.state="moving"
            }
            if(rootZoom.state==="zooming")
            {
                zoomRect.x=zoomArea.mouseX;
                zoomRect.y=zoomArea.mouseY;
                zoomRect.height=0
                zoomRect.width=0
                zoomRect.visible=true;
            }
            if(rootZoom.state==="moving")
            {
                timMov.start()
            }

        }
        onClicked: {
            rootZoom.clicked();
            rootZoom.state="idle";

        }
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


            }
        }


        onReleased: {
            if(rootZoom.state==="zooming"){
                rootZoom.zoom();
                zoomRect.visible=false
                var spanX=(xMax-xMin)
                var spanY=(yMax-yMin)
                xMin=(zoomRect.x)*spanX/rootZoom.width
                xMax=(zoomRect.x+zoomRect.width)*spanX/rootZoom.width
                yMin=yMin+(rootZoom.height-(zoomRect.y+zoomRect.height))*spanY/rootZoom.height
                yMax=yMax-(zoomRect.y)*spanY/rootZoom.height
                checkLimits()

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
            PropertyChanges{target:rootZoom;dur: 300}
        },
        State {
            name: "moving"
            PropertyChanges{target:zoomArea;cursorShape: Qt.ClosedHandCursor}
            PropertyChanges{target:rootZoom;dur: 10}
        },
        State {
            name: "wheeling h"
            PropertyChanges{target:zoomArea;cursorShape: Qt.SizeHorCursor}
            PropertyChanges{target:rootZoom;dur: 300}
        },
        State {
            name: "wheeling v"
            PropertyChanges{target:zoomArea;cursorShape: Qt.SizeVerCursor}
            PropertyChanges{target:rootZoom;dur: 300}
        },
        State {
            name: "idle"
            PropertyChanges{target:zoomArea;cursorShape: Qt.OpenHandCursor}
            PropertyChanges{target:rootZoom;dur: 300}
        }

    ]


    Timer{
        id:timMov
        interval: 50
        onTriggered:
        {
            if( xClick!=zoomArea.mouseX || yClick!=zoomArea.mouseY  )
            {

                var xx=-(zoomArea.mouseX-xClick)
                var yy=-(zoomArea.mouseY-yClick)
                var spanX=(xMax-xMin)
                var spanY=(yMax-yMin)

                xMin+=(xx)*spanX/rootZoom.width
                xMax+=(xx)*spanX/rootZoom.width
                yMin-=(yy)*spanY/rootZoom.height
                yMax-=(yy)*spanY/rootZoom.height
                checkLimits()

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
        width:0
        height:0
        visible:false
    }
}
