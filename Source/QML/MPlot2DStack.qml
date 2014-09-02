import QtQuick 2.0
import MPlotModule 1.0
import "Tools"
import "Models"
//da decommentare per debug con Test
//import QuickRealTimeGraph 1.0

Rectangle{


    id:rootPlotStack

    property var plotProp:[]
    property int plotNumber
    property var markers:[]
    property var frames:[]
    property var colorMaps:[]
    property var markNews:[]
    property bool completed:false
    property var tracks:[["doppler"]]
    property real timeMarker:0
    property var saveMe:[]
    color:"transparent"

    Component.onCompleted:goTim.start(10)

    Timer{id:goTim;onTriggered: completed=true}

    onTimeMarkerChanged:{
        //console.log(timeMarker)
        if(completed)
            for(var i=0;i<lista.count;i++)
                lista.itemAt(i).currentTime=timeMarker
    }

    function modify(p){
        if(p.length>0){
            var l=[]
            var plotIndex=0

            for(var i=0;i<p.length;i++){
                if(p[i]==="$Plot"){
                    l=[];
                    continue;
                }
                if(p[i]==="&Plot")                {
                    lista.itemAt(plotIndex).modello=l
                    plotIndex++
                    continue
                }
                //inizia la lettura
                l[l.length]=p[i]

            }
        }
    }

    function separateMarkers(p){
        if(p.length>0){

            var l=[]
            var nome
            for(var i=0;i<p.length;i++){
                if(p[i]==="$MarkGroup"){
                    l=[];
                    //leggo il nome del plot
                    i++
                    nome=p[i]
                    continue;
                }
                if(p[i]==="&MarkGroup"){
                    //console.log(l)
                    for(var j=0;j<plotNumber;j++)
                        if(lista.itemAt(j).name===nome)
                            lista.itemAt(j).markerItems=l
                    continue
                }
                //inizio la lettura
                l[l.length]=p[i]
            }
        }
    }

    function separateColorMaps(m){
        if(m.length>0){
            var l=[]
            var nome
            for(var i=0;i<m.length;i++){
                if(m[i]==="$MapGroup"){
                    l=[];
                    //leggo il nome del plot
                    i++
                    nome=m[i]
                    continue;
                }
                if(m[i]==="&MapGroup"){                    
                    for(var j=0;j<plotNumber;j++)
                        if(lista.itemAt(j).name===nome)
                            lista.itemAt(j).colorMap=l
                    continue
                }
                //inizio la lettura
                l[l.length]=m[i]
            }
        }
    }

    function separateFrames(p){
        console.log(p)
        if(p.length>0){
            var l=[]
            var nome
            for(var i=0;i<p.length;i++){
                if(p[i]==="$FrameGroup"){
                    l=[];
                    //leggo il nome del plot
                    i++
                    nome=p[i]
                    continue;
                }
                if(p[i]==="&FrameGroup"){
                    //console.log("group",l)
                    for(var j=0;j<plotNumber;j++)
                        if(lista.itemAt(j).name===nome)
                            lista.itemAt(j).fraItems=l
                    continue
                }
                //inizio la lettura
                l[l.length]=p[i]
            }
        }
    }

    function separateTracks(t){
        if(t.length>0){
            var l=[]
            var nome

            for(var i=0;i<t.length;i++){
                if(t[i]==="$TrackGroup"){
                    l=[];
                    //leggo il nome del plot
                    i++
                    nome=t[i]
                    continue;
                }
                if(t[i]==="&TrackGroup"){
                    for(var j=0;j<plotNumber;j++)
                        if(lista.itemAt(j).name===nome)
                            lista.itemAt(j).traksToDraw=l
                    continue
                }
                //inizio la lettura
                l[l.length]=t[i]
            }
        }
    }

    onPlotPropChanged: if(completed)popola()
    onMarkersChanged: if(completed)separateMarkers(markers)
    onFramesChanged: if(completed)separateFrames(frames)
    onTracksChanged: if(completed)separateTracks(tracks)
    onColorMapsChanged: if(completed)separateColorMaps(colorMaps)
    function popola(){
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
        delegate:MPlot2D{
            id: plot
            clip:true
            y:index*rootPlotStack.height/plotNumber
            height:rootPlotStack.height/plotNumber
            width:rootPlotStack.width
            onNMarkChanged: markNews=nMark
            onCurrentTimeChanged:{
                if(curTimeSelected&&completed){
                    //console.log(timeMarker,currentTime)
                    timeMarker=currentTime
                    for(var i=0;i<lista.count;i++)
                        if(i!=index)
                            lista.itemAt(i).currentTime=timeMarker
                }
            }
            onSaveTrackChanged: saveMe=[plot.name,saveTrack]
        }
    }
}





