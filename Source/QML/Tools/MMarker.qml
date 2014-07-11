import QtQuick 2.2
import MPlotModule 1.0
import "../../Plot/Models"

//da decommentare per debug con Test
//import QuickRealTimeGraph 1.0

Rectangle{

    id:rootMarker

    property var items:["$Mark","Marker 1",1,0,0,"red",1,"&Mark"]

    property real max:width
    property real min:0
    property real vMax:10
    property real vMin:0
    signal update
    readonly property var markerRoles:element.strList
    property var newmark:[0,0]
    property real markerNumber
    color:"transparent"



    Component.onCompleted:complete.start(10)
    Timer{id:complete;onTriggered: popola()}


    function getItem(it,index,field)
    {
        var v=it[field+index*nFields]
        return v
    }

    MarkerModel{id:element}

    function modify(it)
    {
        if(it.length>0)
        {

            /*c'è qualcosa dentro p

            allora la lista di elementi è costruita in modo tale che
            i parametri di ogni marker sono contenuti tra i tag $Mark e &Mark

            */

            var l=[]
            var index=0
            var markerIndex=0

            for(var i=0;i<it.length;i++)
            {
                if(it[i]==="$Mark")
                {
                    l=[];
                    index=0;
                    continue;
                }
                if(it[i]==="&Mark")
                {
                    console.log(i,markerIndex)
                    lista.itemAt(markerIndex).modello=l
                    markerIndex++
                    continue
                }
                //inizia la lettura
                l[index]=it[i]
                index++
            }
        }
    }

    onItemsChanged: popola()

    function popola()
    {
        markerNumber=0
        console.log("popolaMarker",items)
        for(var i=0;i<items.length;i++)
            if(items[i]==="$Mark")
                markerNumber++
        console.log("popolato")
        modify(items);
    }



    Repeater{
        id:lista
        model:markerNumber
        anchors.fill:rootMarker
        delegate:
            MCursorX{
            id:cur
            max: rootMarker.max
            min: rootMarker.min
            vMax:rootMarker.vMax
            vMin:rootMarker.vMin
            lineLength:rootMarker.height
            anchors.bottom: lista.bottom
            //valori del modello
            onValueChanged: newmark=[number,value]
            onDeleteMeChanged: newmark=[number]
        }
    }




}
