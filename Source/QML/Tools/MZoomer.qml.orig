import QtQuick 2.0

Rectangle {
    id:rootZoom

    property Rectangle zoomR: zoomRect
    property int xClick:0
    property int yClick:0
    property bool moving:false

    signal clicked
    signal zoom
    signal move
    signal zoomWheelP
    signal zoomWheelM
    color:"transparent"

    state: "idle"

    MouseArea{
        id:zoomArea

        anchors.fill:parent

        onWheel:
        {
            if(wheel.angleDelta.y>0)
                rootZoom.zoomWheelP()
            else
                rootZoom.zoomWheelM()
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

            if(rootZoom.state==="moving")
            {
                zoomRect.x=-(zoomArea.mouseX-xClick)
                zoomRect.y=-(zoomArea.mouseY-yClick)
                xClick=zoomArea.mouseX
                yClick=zoomArea.mouseY
                rootZoom.move();
            }
        }


        onReleased: {
            if(rootZoom.state==="zooming"){
                rootZoom.zoom();
                rootZoom.state="moving"
                zoomRect.visible=false
            }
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
            name: "idle"
            PropertyChanges{target:zoomArea;cursorShape: Qt.OpenHandCursor}
        }

    ]
    Rectangle{
        id:zoomRect
        color:"transparent"
        border.width: 2
        border.color: "white"
    }
}
