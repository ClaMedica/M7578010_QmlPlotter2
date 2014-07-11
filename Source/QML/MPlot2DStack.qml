import QtQuick 2.0
import MPlotModule 1.0
import "../Plot/Models"

//da decommentare per debug con Test
//import QuickRealTimeGraph 1.0

Rectangle{


    id:rootPlotStack

    property var plotProp:["$Plot","name","doppler","xAbsoluteMax",30,"xAbsoluteMin",0,"&Plot",
                            "$Plot","name","acc","xAbsoluteMax",10,"xAbsoluteMin",7,"&Plot"]
    property int plotNumber
    property var markers:["$MarkGroup","doppler",
                          "$Mark","number",1,"&Mark",
                          "$Mark","defaultValue",1,"number",2,"&Mark",
                          "&MarkGroup",
                          "$MarkGroup","acc",
                                  "$Mark","number",1,"&Mark",
                                  "$Mark","defaultValue",2,"number",2,"&Mark",
                                  "&MarkGroup",
      ]
    property var markNews:[]

    color:"transparent"

    Component.onCompleted:{popola();}


    function modify(p)
    {
        if(p.length>0)
        {

            /*c'è qualcosa dentro p

            allora la lista di elementi è costruita in modo tale che
            i parametri di ogni plot sono contenuti tra i tag $Plot e &Plot

            */

            var l=[]
            var plotIndex=0

            for(var i=0;i<p.length;i++)
            {
                if(p[i]==="$Plot")
                {
                    l=[];
                    continue;
                }
                if(p[i]==="&Plot")
                {
                    lista.itemAt(plotIndex).modello=l
                    plotIndex++
                    continue
                }
                //inizia la lettura
                l[l.length]=p[i]

            }
        }
    }

    function separateMarkers(p)
    {
        console.log("elaboro",p)
        if(p.length>0)
        {
            var l=[]
            var nome
            for(var i=0;i<p.length;i++)
            {
                if(p[i]==="$MarkGroup")
                {
                    l=[];
                     //leggo il nome del plot
                    i++
                    nome=p[i]
                    continue;
                }
                if(p[i]==="&MarkGroup")
                {
                    for(var j=0;j<plotNumber;j++)
                        if(lista.itemAt(j).name===nome)
                        {
                            console.log("invio",l)
                            lista.itemAt(j).markerItems=l
                        }

                    continue
                }

                //inizio la lettura
                l[l.length]=p[i]

            }
        }
    }

    onPlotPropChanged: popola()
    onMarkersChanged: separateMarkers(markers)

    function popola()
    {
        plotNumber=0
        for(var i=0;i<plotProp.length;i++)
            if(plotProp[i]==="$Plot")
                plotNumber++
        modify(plotProp);
        separateMarkers(markers)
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
            onNMarkChanged: markNews=[index,nMark]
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





