import QtQuick 2.0
import MPlotModule 1.0
import "Tools"
import "Models"
//da decommentare per debug con Test
//import QuickRealTimeGraph 1.0

Rectangle{
    id:rootPlotRealStack

    property var plotProp:[]
    property int plotNumber

    property bool completed:false

    color:"transparent"

    Component.onCompleted:goTim.start(10)

    Timer{id:goTim;onTriggered: completed=true}

    function modify(p)
    {
        if(p.length>0)
        {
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

    onPlotPropChanged: if(completed)popola()
    function popola()
    {

        plotNumber=0
        for(var i=0;i<plotProp.length;i++)
            if(plotProp[i]==="$Plot")
                plotNumber++
        modify(plotProp);
    }

    Repeater{
        id:lista
        anchors.fill:rootPlotRealStack
        model:plotNumber
        delegate:MPlot2DRealTime{
            id: plot
            clip:true
            y:index*rootPlotRealStack.height/plotNumber
            height:rootPlotRealStack.height/plotNumber
            width:rootPlotRealStack.width
        }
    }

}





