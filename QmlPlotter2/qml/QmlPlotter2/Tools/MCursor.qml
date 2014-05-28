import QtQuick 2.2
import MPlotModule 1.0

Rectangle{

    id:root_cursor

    property int min:  0
    property int max:  100
    property string ori: "Y"
    property int lineW: 100
    property int numero: 1
    property double vMin: 0
    property double vMax: 1
    property bool moving: false
    property bool lock:   false
    property string colore: "red"
    property bool focused: false


    color:"transparent"

    height:ori=="Y"?arrow.height:lineW+arrow.height+label.height
    width:ori=="X"?arrow.height:lineW+arrow.width+label.width

    x:valueToPixel(arrow.value)-arrow.width/2

    y:valueToPixel(arrow.value)-arrow.height/2



    Component.onCompleted:
    {
        arrow.value=(vMax+vMin)/2
        label.text=arrow.value.toFixed(2)
    }

    onYChanged: if(ori=="Y" && moving)
                    label.text=pixelToValue(root_cursor.y).toFixed(2)
    onXChanged: if(ori=="X" && moving)
                    label.text=pixelToValue(root_cursor.x).toFixed(2)

    function pixelToValue(k)
    {
        if(ori=="Y")
            return vMax+(vMin-vMax)*((k+arrow.height/2)-min)/(max-min)
        else
            return vMin+(vMax-vMin)*((k+arrow.width/2)-min)/(max-min)
    }

    function valueToPixel(k)
    {
        if(ori=="Y")
            return min+(max-min)*(k-vMax)/(vMin-vMax)
        else
            return min+(max-min)*(k-vMin)/(vMax-vMin)
    }

    function animate()
    {
        if(focused)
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
        height:ori=="X"?lineW:1
        width:ori=="Y"?lineW:1

        anchors.left:ori=="Y"?root_cursor.left:undefined
        anchors.verticalCenter:ori=="Y"?root_cursor.verticalCenter:undefined

        anchors.bottom:ori=="X"?root_cursor.bottom:undefined
        anchors.horizontalCenter: ori=="X"?root_cursor.horizontalCenter:undefined

        color:arrow.colore
        opacity: 1
    }

    DCursor{
        id:arrow
        orientation: ori=="Y"?0:1
        number:numero
        rotation: ori=="Y"?0:270
        locked:lock
        colore:root_cursor.colore
        MouseArea{
            id:mouseCursor
            anchors.fill:arrow
            enabled: !arrow.locked
            drag.target: root_cursor
            drag.axis: ori=="Y"?"YAxis":"XAxis"
            drag.filterChildren: true

            drag.minimumY: min-arrow.width/2
            drag.maximumY: max-arrow.width/2
            drag.minimumX: min-arrow.width/2
            drag.maximumX: max-arrow.width/2
            onPressed: {root_cursor.focus=true;root_cursor.focused=true;moving=true;}
            onReleased: {
                moving=false;
                if(ori=="Y")
                    arrow.value=pixelToValue(root_cursor.y)
                else
                    arrow.value=pixelToValue(root_cursor.x)
            }
        }


        anchors.left:ori=="Y"?linea.right:undefined
        anchors.verticalCenter:ori=="Y"?root_cursor.verticalCenter:undefined

        anchors.bottom:ori=="X"?linea.top:undefined
        anchors.horizontalCenter: ori=="X"?root_cursor.horizontalCenter:undefined

        height:20
        width:20
    }

    Text{
        id:label
        color:"white"
        font.family: "Courier 10 Pitch"
        font.bold: true

        anchors.left:ori=="Y"?arrow.right:undefined
        anchors.verticalCenter:ori=="Y"?root_cursor.verticalCenter:undefined

        anchors.bottom:ori=="X"?arrow.top:undefined
        anchors.horizontalCenter: ori=="X"?root_cursor.horizontalCenter:undefined

    }

    Keys.onPressed: {
        moving=true;
        switch(event.key)
        {
        case Qt.Key_Left:x=x-1;break;
        case Qt.Key_Right:x=x+1;break;
        case Qt.Key_Up:y=y-1;break;
        case Qt.Key_Down:y=y+1;break;
        case Qt.Key_Exit:arrow.focused=false
        }
        moving=false;
    }

    onFocusedChanged:animate()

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

