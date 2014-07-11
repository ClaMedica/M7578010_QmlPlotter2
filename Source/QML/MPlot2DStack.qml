import QtQuick 2.0
import MPlotModule 1.0
import "../Plot/Models"

//da decommentare per debug con Test
//import QuickRealTimeGraph 1.0

Rectangle{


    id:rootPlotStack

    property var plotProp:["$Plot","xAbsoluteMax",30,"xAbsoluteMin",0,"&Plot",
                            "$Plot","xAbsoluteMax",10,"xAbsoluteMin",7,"&Plot"]
    property int plotNumber

    color:"transparent"

    Component.onCompleted:{console.log("Plot stack completo");popola();}


    function modify(p)
    {

        if(p.length>0)
        {

            /*c'è qualcosa dentro p

            allora la lista di elementi è costruita in modo tale che
            i parametri di ogni plot sono contenuti tra i tag $Plot e &Plot

            */

            var l=[]
            var index=0
            var plotIndex=0

            for(var i=0;i<p.length;i++)
            {
                if(p[i]==="$Plot")
                {
                    l=[];
                    index=0;
                    continue;
                }
                if(p[i]==="&Plot")
                {
                    console.log(i,plotIndex)
                    lista.itemAt(plotIndex).modello=l
                    plotIndex++
                    continue
                }
                //inizia la lettura
                l[index]=p[i]
                index++
            }
        }
    }

    onPlotPropChanged: popola()

    function popola()
    {
        plotNumber=0
        for(var i=0;i<plotProp.length;i++)
            if(plotProp[i]==="$Plot")
                plotNumber++
        console.log("popolato")
        modify(plotProp);
    }

    Repeater{
        id:lista
        anchors.fill:rootPlotStack
        model:plotNumber
        Component.onCompleted: {console.log("Repeater completo");}
        delegate:MPlot2D{
            id: plot
            clip:true
            y:index*rootPlotStack.height/plotNumber
            height:rootPlotStack.height/plotNumber
            width:rootPlotStack.width

            //            markerItems:mngMar.markerList
            //            onMarkerItemsChanged:console.log(markerItems)
            //            onXMaxChanged:audioPlayer.endPos=xMax*1000
            //            onXMinChanged:audioPlayer.startPos=xMin*1000
            //            enableZoom:!player.playing
            //            currentTime:audioPlayer.sliderPos/1000
            //            onCurrentTimeChanged:audioPlayer.sliderPos=currentTime*1000

        }
    }

}





