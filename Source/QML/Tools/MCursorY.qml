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
    property bool focused
    property double valPer: 0.50
    property bool selected:false
    property real value:0.3
    property bool created:false

    color:"transparent"

    height:arrow.height
    width:lineW+arrow.width+label.width

    function updateValue()
    {
        root_cursor.value=(vMin-vMax)*((root_cursor.y+arrow.width/2)-min)/(max-min)+vMax
        if(moving)
            valPer=(y+arrow.width/2-min)/(max-min)
    }

    onYChanged:updateValue()
    onVMaxChanged: updateValue()
    onVMinChanged: updateValue()
    onValueChanged:
    {
        if(created==false)
        {
            valPer=root_cursor.value/(vMax-vMin)
            x=(max-min)*(root_cursor.value-vMin)/(vMax-vMin)-arrow.width/2+min
            created=true
        }
    }

    Component.onCompleted:
    {
        valPer=value/(vMax-vMin)
        y=(max-min)*(root_cursor.value-vMin)/(vMax-vMin)-arrow.width/2+min
        focus=false
        animate()
    }



    onMaxChanged:y=valPer*(max-min)+min-arrow.width/2
    onMinChanged:y=valPer*(max-min)+min-arrow.width/2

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
        height:1
        width:lineW
        anchors.left:root_cursor.left
        anchors.verticalCenter:root_cursor.verticalCenter
        color:arrow.colore
        opacity: 1
    }

    DCursor{
        id:arrow
        orientation: false
        number:numero
        rotation: 0
        locked:lock
        colore:root_cursor.colore

        anchors.left:linea.right
        anchors.verticalCenter:root_cursor.verticalCenter
        height:20
        width:20
    }

    MouseArea{
        id:mouseCursor
        anchors.fill:arrow
        enabled: !arrow.locked
        drag.target: root_cursor
        drag.axis: "YAxis"
        drag.filterChildren: true
        drag.minimumY: min-arrow.width/2
        drag.maximumY: max-arrow.width/2
        onPressed: {root_cursor.focus=true;moving=true;selected=true}
        onReleased: {moving=false;}
    }

    Text{
        id:label
        color:"white"
        font.family: "Courier 10 Pitch"
        font.bold: true
        anchors.left:arrow.right
        anchors.verticalCenter:root_cursor.verticalCenter
        text:root_cursor.value.toFixed(2)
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

