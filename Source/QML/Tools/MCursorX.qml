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
    property double valPer: 0
    property bool selected:false
    property string popUp: "Cursor 1"
    property bool enablePopUp: true
    property double value:0
    property bool created:false

    color:"transparent"

    Component.onCompleted:
    {
        console.log(root_cursor.value,valPer,vMax,vMin)
        focus=false
        selected=false
        animate()
    }

    height:lineW+arrow.height+label.height
    width:arrow.height

    function updateValue()
    {
        value=(vMax-vMin)*((root_cursor.x+arrow.width/2)-min)/(max-min)+vMin
        if(moving)
            valPer=(x+arrow.width/2-min)/(max-min)
    }

    onXChanged:updateValue()
    onVMaxChanged: updateValue()
    onVMinChanged: updateValue()
//    onValueChanged:
//    {
//        if(created==false)
//        {
//            console.log("p",root_cursor.value,valPer,vMax,vMin)
//            valPer=root_cursor.value/(vMax-vMin)
//            x=(max-min)*(root_cursor.value-vMin)/(vMax-vMin)-arrow.width/2+min
//            created=true
//        }
//    }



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

    function showPopUp(){popTim.interval=2000;popTim.start();}
    function hidePopUp(){popTim.interval=200;popTim.start();}

    Rectangle{
        id:linea
        height:lineW
        width:1
        anchors.bottom:root_cursor.bottom
        anchors.horizontalCenter: arrow.horizontalCenter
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
        anchors.left: root_cursor.left
        height:20
        width:20        
    }

    MouseArea{
        id:popMouse
        anchors.fill:arrow
        onEntered: showPopUp()
        onExited: hidePopUp()
        hoverEnabled: true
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
        preventStealing: true
    }
    Rectangle{
        id:popRect
        anchors.top:linea.top
        anchors.left:linea.right
        height:0
        width:0
        opacity:0
        color:Qt.rgba(255,255,255,0.8)
        Behavior on width {NumberAnimation { duration: 300 }}
        Behavior on height {NumberAnimation { duration: 300 }}
        Behavior on opacity {NumberAnimation { duration: 300 }}
        clip:true
        Text{
            id:popText
            color:root_cursor.colore
            font.family: "Courier 10 Pitch"
            font.bold: true
            anchors.fill:parent
            text:root_cursor.popUp
            wrapMode: Text.Wrap

        }
    }

    Timer{
        id:popTim
        interval: 2000
        onTriggered:
        {
            if(enablePopUp && moving==false)
            {
                if(interval==200)
                {
                    popRect.height=0;
                    popRect.width=0;
                    popRect.opacity=0;
                }
                else
                {
                    popRect.width=popText.contentWidth<150?popText.contentWidth:150;
                    popRect.height=popText.contentHeight;
                    popRect.opacity=1;
                }
            }
        }
    }

    Text{
        id:label
        color:"white"
        font.family: "Courier 10 Pitch"
        font.bold: true
        anchors.bottom:arrow.top
        anchors.horizontalCenter: arrow.horizontalCenter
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

