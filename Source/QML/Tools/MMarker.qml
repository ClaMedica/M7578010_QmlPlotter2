import QtQuick 2.2
import MPlotModule 1.0
import "../../Plot/Models"



//da decommentare per debug con Test
//import QuickRealTimeGraph 1.0

Rectangle{

    id:rootMarker

    property var items:["Marker 1",1,0,0,"red",1,"Marker 2",2,1,1,"green",1,"Marker 3",7,2,0,"blue",1]

    property real max:width
    property real min:0
    property real vMax:10
    property real vMin:0
    signal update
    readonly property var markerRoles:element.strList

    color:"transparent"



    Component.onCompleted:popola()

    function getItem(it,index,field)
    {
        var v=it[field+index*nFields]
        return v
    }

    MarkerModel{
        id:element
    }



    function addNewItems(it)
    {
        var nItems=it.length/element.roleCount

        for(var i=0;i<nItems;i++)
        {
            for(var j=0;j<element.roleCount;j++)
                element.setProperty(element.strList[j],items[j+i*element.roleCount])

            mod.append(element)
        }
    }

        onItemsChanged: popola()

        function popola()
        {
            mod.clear()
            addNewItems(items)
        }

        ListModel{id:mod}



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
            }
        }




    }
