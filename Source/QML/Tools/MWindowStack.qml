import QtQuick 2.0
import MPlotModule 1.0

Rectangle {
    property var windows:[]
    id:rootWindowStack

    Component.onCompleted:complete.start(10)
    Timer{id:complete;onTriggered: {completed=true;popola()}}


    function getItem(it,index,field)
    {
        var v=it[field+index*nFields]
        return v
    }

    WindowModel{id:element}

    function modify(it)
    {
        console.log("modify",it)
        if(it.length>0)
        {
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

    onWindowsChanged: if(completed)popola()

    function popola()
    {

        markerCount=0
        //console.log("popolaMarker",items)
        for(var i=0;i<items.length;i++)
            if(items[i]==="$Mark")
                markerCount++
        //console.log("popolato con ",markerCount," marker")
        if(markerCount>0)
            modify(items)
    }
    Repeater{
        model:windows.length
        delegate:
            MWindow{

        }
    }
}
