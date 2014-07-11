import QtQuick 2.2
import MPlotModule 1.0
import "../../Plot/Models"

//da decommentare per debug con Test
//import QuickRealTimeGraph 1.0

Rectangle{

    id:rootMarker

    property var items:["Marker 1",1,0,0,"red",1]

    property real max:width
    property real min:0
    property real vMax:10
    property real vMin:0
    signal update
    readonly property var markerRoles:element.strList
    property var newmark:[0,0]
    color:"transparent"



    Component.onCompleted:complete.start(10)
    Timer{id:complete;onTriggered: popola()}

    function getItem(it,index,field)
    {
        var v=it[field+index*nFields]
        return v
    }

    MarkerModel{id:element}

    function addNewItems(it)
    {
        //è necessario ordinare gli elementi
        var nItems=it.length/element.roleCount

        for(var i=0;i<nItems;i++)
        {
            for(var j=0;j<element.roleCount;j++)
                element.setProperty(element.strList[j],items[j+i*element.roleCount])

            var notFound=true

            for(var k=0;k<mod.count&&notFound;k++)
                if(element.num===mod.get(k).num)
                    notFound=false
            if(notFound)
                mod.append(element)
//            console.log(element.num)
//            console.log("mod count - ",mod.count)
        }
    }

    onItemsChanged: popola()

    function popola()
    {
        mod.clear()
        addNewItems(items)
    }

    ListModel{id:mod;}

    Repeater{
        id:lista
        model:mod
        anchors.fill:rootMarker
        MCursorX{
            id:cur
            max: rootMarker.max
            min: rootMarker.min
            vMax:rootMarker.vMax
            vMin:rootMarker.vMin
            lineLength:rootMarker.height
            anchors.bottom: lista.bottom
            //valori del modello
            popUp:  mex
            defaultValue: def
            number: num
            lock:   blo
            colore: col
            visible: vis
            onValueChanged: newmark=[number,value]
            onDeleteMeChanged: newmark=[number]
        }
    }




}
