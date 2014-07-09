import QtQuick 2.2
import MPlotModule 1.0
//da decommentare per debug con Test
//import QuickRealTimeGraph 1.0

Rectangle{

    id:root_cursor

    property int min:  0
    property int max:  100
    property int lineLength: 100
    property int number: 1
    property real vMin: 0
    property real vMax: 1
    property bool moving: false
    property bool lock:   false
    property string colore: "red"
    property real valPer: (x+arrow.width/2-min)/(max-min)
    property bool selected:false
    property string popUp: "Cursor 1"
    property bool enablePopUp: true
    property real defaultValue:0
    property real value:0
    property real realX:x+arrow.width/2
    property bool deleteMe:false
    property bool deselectOnRelease:false
    color:"transparent"



    Component.onCompleted:
    {
        focus=false
        selected=false
        animate()
    }

    height:lineLength+arrow.height+label.height
    width:arrow.height
    visible:(realX<min || realX>max)?false:true
    onXChanged:value=(vMax-vMin)*((root_cursor.x+arrow.width/2)-min)/(max-min)+vMin
    onVMaxChanged: updateX(value)
    onVMinChanged: updateX(value)

    onDefaultValueChanged:updateX(root_cursor.defaultValue)

    function updateX(v)
    {
        valPer=(v-vMin)/(vMax-vMin)
        x=(max-min)*valPer-arrow.width/2+min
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

    function showPopUp(){popTim.interval=2000;popTim.start();}
    function hidePopUp(){popTim.interval=200;popTim.start();}

    Rectangle{
        id:linea
        height:lineLength
        width:1
        anchors.bottom:root_cursor.bottom
        anchors.horizontalCenter: arrow.horizontalCenter
        color:arrow.colore
        opacity: 1
    }

    DCursor{
        id:arrow
        orientation: true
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
        onReleased: {
            moving=false;
            valPer=(root_cursor.x+arrow.width/2-min)/(max-min)
            if(deselectOnRelease)
                selected=false
        }
        preventStealing: true
    }
    Rectangle{
        id:popRect
        anchors.top:linea.top
        anchors.left:linea.right
        border.width: 3
        border.color: lock?"red":"black"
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
            anchors.margins: popRect.border.width
            text:root_cursor.popUp
            wrapMode: Text.Wrap

        }
    }

    Timer{
        id:popTim
        interval: 1500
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
                    var bor=2*popRect.border.width
                    popRect.width=popText.contentWidth<150?bor+popText.contentWidth:bor+150;
                    popRect.height=2*popRect.border.width+popText.contentHeight;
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
        case Qt.Key_Delete:root_cursor.deleteMe=true;break;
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

