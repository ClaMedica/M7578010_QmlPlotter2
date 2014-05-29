import QtQuick 2.2
import MPlotModule 1.0

Rectangle {
    id:curXY

    property int spanX:  100
    property int spanY:  100
    property int lineWX: 100
    property int lineWY: 100
    property int numero: 1
    property double vMinX:  0
    property double vMaxX:  1
    property double vMinY:  0
    property double vMaxY:  1

    property bool lock:   false
    property string colore: "red"

    color:"transparent"

    height: curX.height
    width:curY.width

    MCursor{
        id:curX
        ori: "X"
        lineW: curXY.lineWX
        numero: curXY.numero
        lock:true
        colore:curXY.colore
        anchors.bottom:curXY.bottom
        min:  0
        max:  spanX
        vMin: curXY.vMinX
        vMax: curXY.vMaxX
        focused: cross.focus

    }

    MCursor{
        id:curY
        ori: "Y"
        lineW: curXY.lineWY
        numero: curXY.numero
        lock:true
        colore:curXY.colore
        anchors.left:curXY.left
        min:  curXY.height-curXY.lineWX
        max:  min+spanY
        vMin: curXY.vMinY
        vMax: curXY.vMaxY
        focused: cross.focus

    }

    Rectangle
    {
     id: dragProxy;
     width: 10; height:10; color:"transparent"; // make me invisible

     property variant dragObjects:[curX,curY];

     property int lastX;
     property int lastY;

     onXChanged:
     {
      var deltaX = x - lastX;
      for(var i = 0; i < dragObjects.length; ++i)
       dragObjects[i].x += deltaX;
      lastX = x;
     }

     onYChanged:
     {
      var deltaY = y - lastY;
      for(var i = 0; i < dragObjects.length; ++i)
       dragObjects[i].y += deltaY;
      lastY = y;
     }
    }

    Rectangle{
        id:cross

        anchors.top:curY.top
        anchors.bottom:curY.bottom
        anchors.left:curX.left
        anchors.right:curX.right

        color:curXY.colore
        opacity: 0.3

        MouseArea{
            id:mouse
            anchors.fill:cross
            enabled: !curXY.lock
            drag.target: dragProxy
            drag.axis: "XandYAxis"
            drag.filterChildren: true
            drag.minimumX: -spanX/2
            drag.maximumX: spanX/2
            drag.minimumY: -spanY/2
            drag.maximumY: spanY/2
            onPressed: {
                cross.focus=true;
                curX.moving=true;
                curY.moving=true}
            onReleased: {curX.moving=false;curY.moving=false;}
        }

        Keys.onPressed: {
            curX.moving=true;curY.moving=true
            switch(event.key)
            {
            case Qt.Key_Left:curX.x=curX.x-1;break;
            case Qt.Key_Right:curX.x=curX.x+1;break;
            case Qt.Key_Up:curY.y=curY.y-1;break;
            case Qt.Key_Down:curY.y=curY.y+1;break;
            case Qt.Key_Escape:cross.focus=false;break;
            }
            curX.moving=false;curY.moving=false;
        }


    }






}
