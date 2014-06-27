import QtQuick 2.2
import MPlotModule 1.0
//da decommentare per debug con Test
//import QuickRealTimeGraph 1.0

Rectangle{

    id:root_cursor

    property int min:  0
    property int max:  100
    property int lineW: 100
    property int numero: 1
    property double vMin: 0
    property double vMax: 1
    property bool moving: false
    property bool lock:   false
    property string colore: "red"
    property double valPer: 0.50
    property bool selected:false


    color:"transparent"

    height:lineW+arrow.height+label.height
    width:arrow.height

    function updateValue()
    {
        arrow.value=(vMax-vMin)*((root_cursor.x+arrow.width/2)-min)/(max-min)+vMin
        if(moving)
            valPer=(x+arrow.width/2-min)/(max-min)
    }

    onXChanged:updateValue()
    onVMaxChanged: updateValue()
    onVMinChanged: updateValue()

    Component.onCompleted:
    {
        arrow.value=(vMax+vMin)/2
        x=(max-min)*(arrow.value-vMin)/(vMax-vMin)-arrow.width/2+min
        focus=false
        selected=false
        animate()
    }

    onMaxChanged:x=valPer*(max-min)+min-arrow.width/2
    onMinChanged:x=valPer*(max-min)+min-arrow.width/2
    function animate()
    {
        if(selected)
        {
            animOpa.start()
            label.opacity=1
        }
        else
        {
            animOpa.stop()
            arrow.opacity=1
            label.opacity=0
        }
    }


    Rectangle{
        id:linea
        height:lineW
        width:1
        anchors.bottom:root_cursor.bottom
        anchors.horizontalCenter: root_cursor.horizontalCenter
        color:arrow.colore
        opacity: 1
    }

    DCursor{
        id:arrow
        orientation: true
        number:numero
        rotation: 270
        locked:lock
        colore:root_cursor.colore
        anchors.bottom:linea.top
        anchors.horizontalCenter: root_cursor.horizontalCenter
        height:20
        width:20
    }

    MouseArea{
        id:mouseCursor
        anchors.fill:arrow
        enabled: !arrow.locked
        drag.target: root_cursor
        drag.axis: "XAxis"
        drag.filterChildren: true
        drag.minimumX: min-arrow.width/2
        drag.maximumX: max-arrow.width/2
        onPressed: {root_cursor.focus=true;moving=true;selected=true}
        onReleased: {moving=false}
    }

    Text{
        id:label
        color:"white"
        font.family: "Courier 10 Pitch"
        font.bold: true
        anchors.bottom:arrow.top
        anchors.horizontalCenter: root_cursor.horizontalCenter
        text:arrow.value.toFixed(2)
    }

    Keys.onPressed: {
        moving=true;
        switch(event.key)
        {
        case Qt.Key_Left:x=x-1;break;
        case Qt.Key_Right:x=x+1;break;
        case Qt.Key_Up:y=y-1;break;
        case Qt.Key_Down:y=y+1;break;
        case Qt.Key_Escape:root_cursor.focus=false;selected=false;break;
        }
        moving=false;
    }

    onSelectedChanged: animate()
    onFocusChanged: selected=focus

    SequentialAnimation{
        id:animOpa
        loops: Animation.Infinite
        NumberAnimation {
            target: arrow
            property: "opacity"
            to:0
            duration: 500
            easing.type: Easing.InOutSine
        }
        NumberAnimation {
            target: arrow
            property: "opacity"
            to:1
            duration: 500
            easing.type: Easing.InOutSine
        }
    }




}

