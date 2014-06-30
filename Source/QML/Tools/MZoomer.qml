import QtQuick 2.0

Rectangle {
    id:rootZoom
    property int xOri:0
    property int yOri:0
    property int wRecZ:0
    property int hRecZ:0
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

                xOri=zoomArea.mouseX;
                yOri=zoomArea.mouseY;
            }
        }
        onClicked: {rootZoom.clicked();rootZoom.state="idle";}
        onPositionChanged: {

            if(rootZoom.state==="zooming")
            {

                var w=zoomArea.mouseX-xOri
                var h=zoomArea.mouseY-yOri
                wRecZ=Math.abs(w)
                hRecZ=Math.abs(h)

                if(w<0)
                    zoomRect.x=zoomArea.mouseX
                else
                    zoomRect.x=xOri
                if(h<0)
                    zoomRect.y=zoomArea.mouseY
                else
                    zoomRect.y=yOri
                zoomRect.visible=true;
                console.log("zio brigante")
            }

            if(rootZoom.state==="moving")
            {
                wRecZ=rootZoom.width
                hRecZ=rootZoom.height
                xOri=-(zoomArea.mouseX-xClick)
                yOri=-(zoomArea.mouseY-yClick)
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
        x:xOri
        y:yOri
        width: wRecZ
        height: hRecZ
        color:"transparent"
        border.width: 2
        border.color: "white"
        visible:false
    }
}
