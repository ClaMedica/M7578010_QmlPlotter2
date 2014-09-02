import QtQuick 2.0
import MPlotModule 1.0
import "Tools"
import "Models"
//da decommentare per debug con Test
//import QuickRealTimeGraph 1.0
Rectangle {

    property string name: modP.name
    property var modello:[]
    property alias xMax: plotter.xMax
    property alias xMin: plotter.xMin
    property alias yMax: plotter.yMax
    property alias yMin: plotter.yMin
    property var saveTrack:[]

    property bool drawed:false

    //zoomer
    property real zoomSpeed:modP.zoomSpeed
    property bool enableZoom: true

    //markermanager
    property alias markerItems:mark.items
    readonly property var markerRoles:mark.markerRoles
    property var nMark

    //framesManager
    property alias fraItems:fra.frames

    //time cursor
    property real currentTime:0
    property bool curTimeSelected:curTime.selected

    property var traksToDraw:[]

    //Colormap
    property var colorMap:[]

    id: rootPlot

    PlotModel{
        id:modP
        onEnableTimeCursorChanged:curTime.modello=["visible",modP.enableTimeCursor]
    }

    //onCurTimeSelectedChanged: console.log(name,curTimeSelected)
    onCurrentTimeChanged: if(!curTime.selected)curTime.modello=["val",currentTime]

    onModelloChanged:
    {
        //questo modello carica una stringa composta dalla role e poi dal valore

        if(modello.length%2===0 && modello.length>=2)
        {
            //console.log("modello - ",modello)
            for(var i=0;i<modello.length;i+=2)
                modP.setProperty(modello[i],modello[i+1])

        }
    }

    border.width: 1

    color: Qt.rgba(0.1, 0.1, 0.1)
    border.color: "black"

    onTraksToDrawChanged:{

        if(traksToDraw.length>0)
        {
            console.log(name,traksToDraw)
            var l=[]
            var index=0
            var trackIndex=0

            for(var i=0;i<traksToDraw.length;i++)
            {
                if(traksToDraw[i]==="$Track")
                {
                    l=[];
                    index=0;
                    continue;
                }
                if(traksToDraw[i]==="&Track")
                {
                    var indPo=l.indexOf("pointer")+1
                    plotter.drawP(l[indPo],trackIndex);
                    trackIndex++
                    continue
                }
                //inizia la lettura
                l[index]=traksToDraw[i]
                index++
            }



            drawed=true
        }
        else
            plotter.clearGraph()

    }

    Rectangle{
        id: rRightMargin
        color: "transparent"
        width: modP.rightMargin
        anchors.top: rootPlot.top
        anchors.bottom: rootPlot.bottom
        anchors.right: rootPlot.right
    }

    Rectangle{
        id: rTopMargin
        color: "transparent"
        height: modP.topMargin
        anchors.top: rootPlot.top
        anchors.left: rootPlot.left
        anchors.right: rootPlot.right
    }

    Rectangle{
        id: rLeftMargin
        color: "transparent"
        width: modP.leftMargin
        anchors.bottom: rootPlot.bottom
        anchors.top: rootPlot.top
        anchors.left: rootPlot.left

    }

    Rectangle{
        id: rBottomMargin
        color: "transparent"
        height: modP.bottomMargin
        anchors.bottom: rootPlot.bottom
        anchors.left: rootPlot.left
        anchors.right: rootPlot.right
    }

    DVAxes{ //Y AXIS LABELS
        id: yAxisLabels
        anchors.bottom: parent.bottom
        anchors.top: parent.top
        anchors.right: yAxisNotches.left
        anchors.left: parent.left
        major:modP.yGridLines
        minor:modP.ySubGridLines
        max:plotter.yMax
        min:plotter.yMin
        topMargin: modP.topMargin
        bottomMargin: modP.bottomMargin

        // Y Axis General properties
        format:            modP.yALFormat
        decimalsMaj:       modP.yALDecimalsMaj
        decimalsMin:       modP.yALDecimalsMin
        dateTimeformatMaj: modP.yALDateTimeformatMaj
        dateTimeformatMin: modP.yALDateTimeformatMin
        //Y Proprietà del testo Major
        fontMajFamily:     modP.yALMajFontFamily
        fontMajColor:      modP.yALMajFontColor
        fontMajSize:       modP.yALMajFontSize
        textMajDist:       modP.yALMajTextDist
        textMajVisible:    modP.yALMajTextVisible
        opacityMaj:        modP.yALMajOpacity
        //Y Proprietà del testo Minor
        fontMinFamily:     modP.yALMinFontFamily
        fontMinColor:      modP.yALMinFontColor
        fontMinSize:       modP.yALMinFontSize
        textMinDist:       modP.yALMinTextDist
        textMinVisible:    modP.yALMinTextVisible
        opacityMin:        modP.yALMinOpacity
        // Y Axis unit of measure
        unitOfMeasure:               modP.yAUOM
        unitOfMeasureVisible:        modP.yAUOMVisible
        fontUOMFamily:               modP.yAFontUOMFamily
        fontUOMColor:                modP.yAFontUOMColor
        fontUOMSize:                 modP.yAFontUOMSize
        textUOMDist:                 modP.yATextUOMDist
        opacityUOM:                  modP.yAOpacityUOM
        unitOfMeasureRotation:       modP.yAUOMRotation
    }

    PlotGrid2D{ //Y AXIS NOTECHES
        id: yAxisNotches
        visible: true
        anchors.top: rTopMargin.bottom
        anchors.bottom: rBottomMargin.top
        anchors.right: rCenter.left
        width: modP.yNotchLenght
        anchors.margins:0

        lineColor: plotter_grid.lineColor
        lineWidth: plotter_grid.lineWidth
        stippleEn: false

        lineColorSub: plotter_grid.lineColorSub
        lineWidthSub: plotter_grid.lineWidthSub
        stippleEnSub: false

        xMax: 1
        xMin: 0
        yMax: plotter.yMax
        yMin: plotter.yMin

        numXlines: 0
        numXlinesSub: 0
        numYlines: plotter_grid.numYlines
        numYlinesSub: plotter_grid.numYlinesSub

        clip: true
    }

    DHAxes{  //X AXIS LABELS
        id: xAxisLabels
        anchors.bottom: parent.bottom
        anchors.top: xAxisNotches.bottom
        anchors.right: parent.right
        anchors.left: parent.left
        major:modP.xGridLines
        minor:modP.xSubGridLines
        max: plotter.xMax
        min: plotter.xMin
        leftMargin: modP.leftMargin
        rightMargin: modP.rightMargin

        // X Axis General properties
        format:             modP.xALFormat
        decimalsMaj:        modP.xALDecimalsMaj
        decimalsMin:        modP.xALDecimalsMin
        dateTimeformatMaj:  modP.xALDateTimeformatMaj
        dateTimeformatMin:  modP.xALDateTimeformatMin
        //X Proprietà del testo Major
        fontMajFamily:     modP.xALMajFontFamily
        fontMajColor:      modP.xALMajFontColor
        fontMajSize:       modP.xALMajFontSize
        textMajDist:       modP.xALMajTextDist
        textMajVisible:    modP.xALMajTextVisible
        opacityMaj:        modP.xALMajOpacity
        //X Proprietà del testo Minor
        fontMinFamily:     modP.xALMinFontFamily
        fontMinColor:      modP.xALMinFontColor
        fontMinSize:       modP.xALMinFontSize
        textMinDist:       modP.xALMinTextDist
        textMinVisible:    modP.xALMinTextVisible
        opacityMin:        modP.xALMinOpacity
        // X Axis unit of measure
        unitOfMeasure:               modP.xAUOM
        unitOfMeasureVisible:        modP.xAUOMVisible
        fontUOMFamily:               modP.xAFontUOMFamily
        fontUOMColor:                modP.xAFontUOMColor
        fontUOMSize:                 modP.xAFontUOMSize
        textUOMDist:                 modP.xATextUOMDist
        opacityUOM:                  modP.xAOpacityUOM
        unitOfMeasureRotation:       modP.xAUOMRotation
    }

    PlotGrid2D{ //X AXIS NOTECHES
        id: xAxisNotches
        visible: true
        anchors.top: rCenter.bottom
        anchors.right: rRightMargin.left
        anchors.left: rLeftMargin.right
        height: modP.xNotchLenght
        anchors.margins:0

        lineColor: plotter_grid.lineColor
        lineWidth: plotter_grid.lineWidth
        stippleEn: false

        lineColorSub: plotter_grid.lineColorSub
        lineWidthSub: plotter_grid.lineWidthSub
        stippleEnSub: false

        xMax: plotter.xMax
        xMin: plotter.xMin
        yMax: 1
        yMin: 0

        numXlines: plotter_grid.numXlines
        numXlinesSub: plotter_grid.numXlinesSub
        numYlines: 0
        numYlinesSub: 0
        clip: true
    }

    Rectangle{
        id: rCenter
        color: rootPlot.color

        anchors.bottom: rBottomMargin.top
        anchors.top: rTopMargin.bottom
        anchors.left: rLeftMargin.right
        anchors.right: rRightMargin.left
        //prima la griglia
        PlotGrid2D{
            id: plotter_grid
            visible: true
            anchors.fill: parent
            anchors.margins:0
            stippleEn: false
            stippleEnSub: false

            xMax: plotter.xMax
            xMin: plotter.xMin
            yMax: plotter.yMax
            yMin: plotter.yMin

            clip: true

            lineColor: modP.gridLineColor
            lineWidth: modP.gridLineWidth

            lineColorSub:modP.subGridLineColor
            lineWidthSub:modP.subGridLineWidth

            numXlines:   modP.xGridLines
            numYlines:   modP.yGridLines
            numXlinesSub:modP.xSubGridLines
            numYlinesSub:modP.ySubGridLines
        }

        //analisi a colormap
        MColorMap{
            id:map
            anchors.fill:parent
            colorMap: rootPlot.colorMap
            min:Math.abs(plotter.xAbsoluteMin-plotter.xMin)/Math.abs(plotter.xAbsoluteMin-plotter.xAbsoluteMax)
            max:1-Math.abs(plotter.xAbsoluteMax-plotter.xMax)/Math.abs(plotter.xAbsoluteMin-plotter.xAbsoluteMax)
        }

        //tracce
        Plot2DStationary {
            id: plotter
            anchors.fill: parent
            anchors.margins: 2
            clip: true
            plotName: modP.name
            trackColors:modP.tColor
            //trackNames:modP.tName
            lineWidth: modP.tThick

            xMax: zoomer.xMax
            xMin: zoomer.xMin
            yMax: zoomer.yMax
            yMin: zoomer.yMin

            xAbsoluteMax: modP.xAbsoluteMax
            xAbsoluteMin: modP.xAbsoluteMin
            yAbsoluteMax: modP.yAbsoluteMax
            yAbsoluteMin: modP.yAbsoluteMin
        }

        //cursore Y
        MCursorY
        {
            min:2
            max:rCenter.height-2
            lineLength: rCenter.width
            vMax:plotter.yMax
            vMin:plotter.yMin
            colore:"green"
            anchors.left: rCenter.left
            value: 0
        }

        //cursore tempo
        MCursorX{
            id:curTime
            min:2               //margini
            max:rCenter.width-2 //margini
            lineLength: rCenter.height
            vMax:plotter.xMax
            vMin:plotter.xMin
            anchors.bottom: rCenter.bottom
            deselectOnRelease: true
            onValueChanged: if(curTime.selected)rootPlot.currentTime=value
            modello:["color","green","popUp","Time"]
        }

        //Markers
        MMarker{
            id:mark
            anchors.fill: parent
            anchors.margins: 2
            vMax:plotter.xMax
            vMin:plotter.xMin
            onNewmarkChanged:
                if(completed)
                    nMark=[rootPlot.name,newmarkNum,newmark]
        }

        //zoomer
        MZoomer{
            id:zoomer
            anchors.fill:parent
            anchors.margins: 2
            onClicked: parent.focus=true
            state: "idle"
            enabled: rootPlot.enableZoom

            xMax: plotter.xAbsoluteMax
            xMin: plotter.xAbsoluteMin
            yMax: plotter.yAbsoluteMax
            yMin: plotter.yAbsoluteMin

            xAbsoluteMax: plotter.xAbsoluteMax
            xAbsoluteMin: plotter.xAbsoluteMin
            yAbsoluteMax: plotter.yAbsoluteMax
            yAbsoluteMin: plotter.yAbsoluteMin
            zoomInc: modP.zoomSpeed
        }

        //analisi a frame
        MFrameStack{
            id:fra
            anchors.fill:parent
            xMin:plotter.xMin
            xMax:plotter.xMax
            yMin:plotter.yMin
            yMax:plotter.yMax
            onZoomThisChanged: zoomer.setZoom(zoomThis)
        }



        Keys.onPressed: {

            switch(event.key)
            {
            case Qt.Key_H:zoomer.state="wheeling h";break;
            case Qt.Key_Z:zoomer.state="zooming";break;
            case Qt.Key_V:zoomer.state="wheeling v";break;
            case Qt.Key_E:zoomer.restore();break;
            case Qt.Key_S:saveTrack=[xMin,xMax];break;
            }

        }
        Keys.onReleased: zoomer.state="idle"

    }

}





//    MXYCursor{
//        id:v1

//        dragXmin: 0
//        dragXmax: 100
//        dragYmin: rCenter.y
//        dragYmax: rCenter.y+rCenter.height

//        lineLengthX:rCenter.height
//        lineLengthY:rCenter.width

//        vMaxX: plotter.xMax
//        vMinX: plotter.xMin
//        vMaxY: plotter.yMax
//        vMinY: plotter.yMin
//        colore:"red"

//        anchors.bottom: rCenter.bottom
//        anchors.left: rCenter.left
//    }
