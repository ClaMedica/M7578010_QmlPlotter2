import QtQuick 2.0
import MPlotModule 1.0
import "Tools"
//da decommentare per debug con Test
//import QuickRealTimeGraph 1.0
Rectangle {

    property alias xMax: plotter.xMax
    property alias xMin: plotter.xMin
    property alias yMax: plotter.yMax
    property alias yMin: plotter.yMin

    property alias xAbsoluteMax: plotter.xAbsoluteMax
    property alias xAbsoluteMin: plotter.xAbsoluteMin
    property alias yAbsoluteMax: plotter.yAbsoluteMax
    property alias yAbsoluteMin: plotter.yAbsoluteMin

    property color gridLineColor: Qt.rgba(1, 1, 1)
    property real gridLineWidth: 3
    property color subGridLineColor: Qt.rgba(0.2, 0.2, 0.2)
    property real subGridLineWidth: 1
    property real xGridLines: 4
    property real yGridLines: 9
    property real xSubGridLines: 1
    property real ySubGridLines: 4

    property real xNotchLenght: 5
    property real yNotchLenght: 5

    // X Axis General properties
    property real xAxisLabelsFormat: AxisSettings.EFORMAT_TIME
    property real xAxisLabelsDecimalsMaj: 0
    property real xAxisLabelsDecimalsMin: 0
    property string xAxisLabelsDateTimeformatMaj: "mm:ss.zzz"
    property string xAxisLabelsDateTimeformatMin: "ss.zzz"
    //X Proprietà del testo Major
    property string xAxisLabelsMajFontFamily: "ubuntu"
    property string xAxisLabelsMajFontColor: "white"
    property real xAxisLabelsMajFontSize: 12
    property real xAxisLabelsMajTextDist: 5
    property bool xAxisLabelsMajTextVisible: true
    property real xAxisLabelsMajOpacity: 1.0
    //X Proprietà del testo Minor
    property string xAxisLabelsMinFontFamily: "ubuntu"
    property color xAxisLabelsMinFontColor: Qt.rgba(0.5, 0.5, 0.5)
    property real xAxisLabelsMinFontSize: 10
    property real xAxisLabelsMinTextDist: 2
    property bool xAxisLabelsMinTextVisible: true
    property real xAxisLabelsMinOpacity: 1.0
    // X Axis unit of measure
    property string xAxisUnitOfMeasure: "[mm:ss.zzz]"
    property bool xAxisUnitOfMeasureVisible: true
    property string xAxisFontUOMFamily: "ubuntu"
    property color xAxisFontUOMColor: Qt.rgba(0.8, 0.8, 0.8)
    property real xAxisFontUOMSize: 14
    property real xAxisTextUOMDist: 10
    property real xAxisOpacityUOM: 1.0
    property real xAxisUnitOfMeasureRotation: 0
    // Y Axis General properties
    property real yAxisLabelsFormat: AxisSettings.EFORMAT_FLOAT
    property real yAxisLabelsDecimalsMaj: 1
    property real yAxisLabelsDecimalsMin: 2
    property string yAxisLabelsDateTimeformatMaj: ""
    property string yAxisLabelsDateTimeformatMin: ""
    //Y Proprietà del testo Major
    property string yAxisLabelsMajFontFamily: "ubuntu"
    property string yAxisLabelsMajFontColor: "white"
    property real yAxisLabelsMajFontSize: 12
    property real yAxisLabelsMajTextDist: 5
    property bool yAxisLabelsMajTextVisible: true
    property real yAxisLabelsMajOpacity: 1.0
    //Y Proprietà del testo Minor
    property string yAxisLabelsMinFontFamily: "ubuntu"
    property color yAxisLabelsMinFontColor: Qt.rgba(0.5, 0.5, 0.5)
    property real yAxisLabelsMinFontSize: 10
    property real yAxisLabelsMinTextDist: 2
    property bool yAxisLabelsMinTextVisible: true
    property real yAxisLabelsMinOpacity: 1.0
    // y Axis unit of measure
    property string yAxisUnitOfMeasure: "[unit]"
    property bool yAxisUnitOfMeasureVisible: true
    property string yAxisFontUOMFamily: "ubuntu"
    property color yAxisFontUOMColor: Qt.rgba(0.8, 0.8, 0.8)
    property real yAxisFontUOMSize: 14
    property real yAxisTextUOMDist: 5
    property real yAxisOpacityUOM: 1.0
    property real yAxisUnitOfMeasureRotation: -90

    property bool drawed:false

    property var plotColors: ["red", "blue", "green", "yellow"]

    property real topMargin: 50
    property real bottomMargin: 60
    property real leftMargin: 80
    property real rightMargin: 100

    //zoomer
    property real zoomSpeed:300
    property bool enableZoom: true

    //markermanager
    property alias markerItems:mark.items
    readonly property var markerRoles:mark.markerRoles
    property var nMark:mark.newmark

    //time cursor
    property bool enableTimeCursor:false
    property real timeCursor:0
    property real currentTime:0

    id: rootPlot


    border.width: 1

    color: Qt.rgba(0.1, 0.1, 0.1)
    border.color: "black"
    Behavior on width {NumberAnimation { duration: 1000 }}


    function draw(a)
    {
        plotter.drawP(a)
        drawed=true
    }

    Rectangle{
        id: rRightMargin
        color: "transparent"
        width: rightMargin
        anchors.top: rootPlot.top
        anchors.bottom: rootPlot.bottom
        anchors.right: rootPlot.right
    }

    Rectangle{
        id: rTopMargin
        color: "transparent"
        height: topMargin
        anchors.top: rootPlot.top
        anchors.left: rootPlot.left
        anchors.right: rootPlot.right
    }

    Rectangle{
        id: rLeftMargin
        color: "transparent"
        width: leftMargin
        anchors.bottom: rootPlot.bottom
        anchors.top: rootPlot.top
        anchors.left: rootPlot.left

    }

    Rectangle{
        id: rBottomMargin
        color: "transparent"
        height: bottomMargin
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
        major:yGridLines
        minor:ySubGridLines
        max:plotter.yMax
        min:plotter.yMin

        // Y Axis General properties
          format:             rootPlot.yAxisLabelsFormat
          decimalsMaj:        rootPlot.yAxisLabelsDecimalsMaj
          decimalsMin:        rootPlot.yAxisLabelsDecimalsMin
          dateTimeformatMaj:  rootPlot.yAxisLabelsDateTimeformatMaj
          dateTimeformatMin:  rootPlot.yAxisLabelsDateTimeformatMin
        //Y Proprietà del testo Major
          fontMajFamily:     rootPlot.yAxisLabelsMajFontFamily
          fontMajColor:      rootPlot.yAxisLabelsMajFontColor
          fontMajSize:       rootPlot.yAxisLabelsMajFontSize
          textMajDist:       rootPlot.yAxisLabelsMajTextDist
          textMajVisible:    rootPlot.yAxisLabelsMajTextVisible
          opacityMaj:        rootPlot.yAxisLabelsMajOpacity
        //Y Proprietà del testo Minor
          fontMinFamily:     rootPlot.yAxisLabelsMinFontFamily
          fontMinColor:      rootPlot.yAxisLabelsMinFontColor
          fontMinSize:       rootPlot.yAxisLabelsMinFontSize
          textMinDist:       rootPlot.yAxisLabelsMinTextDist
          textMinVisible:    rootPlot.yAxisLabelsMinTextVisible
          opacityMin:        rootPlot.yAxisLabelsMinOpacity
        // Y Axis unit of measure
          unitOfMeasure:               rootPlot.yAxisUnitOfMeasure
          unitOfMeasureVisible:        rootPlot.yAxisUnitOfMeasureVisible
          fontUOMFamily:               rootPlot.yAxisFontUOMFamily
          fontUOMColor:                rootPlot.yAxisFontUOMColor
          fontUOMSize:                 rootPlot.yAxisFontUOMSize
          textUOMDist:                 rootPlot.yAxisTextUOMDist
          opacityUOM:                  rootPlot.yAxisOpacityUOM
          unitOfMeasureRotation:       rootPlot.yAxisUnitOfMeasureRotation
    }

    PlotGrid2D{ //Y AXIS NOTECHES
        id: yAxisNotches
        visible: true
        anchors.top: rTopMargin.bottom
        anchors.bottom: rBottomMargin.top
        anchors.right: rCenter.left
        width: rootPlot.yNotchLenght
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
        major:xGridLines
        minor:xSubGridLines
        max: plotter.xMax
        min: plotter.xMin

        // X Axis General properties
          format:             rootPlot.xAxisLabelsFormat
          decimalsMaj:        rootPlot.xAxisLabelsDecimalsMaj
          decimalsMin:        rootPlot.xAxisLabelsDecimalsMin
          dateTimeformatMaj:  rootPlot.xAxisLabelsDateTimeformatMaj
          dateTimeformatMin:  rootPlot.xAxisLabelsDateTimeformatMin
        //X Proprietà del testo Major
          fontMajFamily:     rootPlot.xAxisLabelsMajFontFamily
          fontMajColor:      rootPlot.xAxisLabelsMajFontColor
          fontMajSize:       rootPlot.xAxisLabelsMajFontSize
          textMajDist:       rootPlot.xAxisLabelsMajTextDist
          textMajVisible:    rootPlot.xAxisLabelsMajTextVisible
          opacityMaj:        rootPlot.xAxisLabelsMajOpacity
        //X Proprietà del testo Minor
          fontMinFamily:     rootPlot.xAxisLabelsMinFontFamily
          fontMinColor:      rootPlot.xAxisLabelsMinFontColor
          fontMinSize:       rootPlot.xAxisLabelsMinFontSize
          textMinDist:       rootPlot.xAxisLabelsMinTextDist
          textMinVisible:    rootPlot.xAxisLabelsMinTextVisible
          opacityMin:        rootPlot.xAxisLabelsMinOpacity
        // X Axis unit of measure
          unitOfMeasure:               rootPlot.xAxisUnitOfMeasure
          unitOfMeasureVisible:        rootPlot.xAxisUnitOfMeasureVisible
          fontUOMFamily:               rootPlot.xAxisFontUOMFamily
          fontUOMColor:                rootPlot.xAxisFontUOMColor
          fontUOMSize:                 rootPlot.xAxisFontUOMSize
          textUOMDist:                 rootPlot.xAxisTextUOMDist
          opacityUOM:                  rootPlot.xAxisOpacityUOM
          unitOfMeasureRotation:       rootPlot.xAxisUnitOfMeasureRotation
    }

    PlotGrid2D{ //X AXIS NOTECHES
        id: xAxisNotches
        visible: true
        anchors.top: rCenter.bottom
        anchors.right: rRightMargin.left
        anchors.left: rLeftMargin.right
        height: rootPlot.xNotchLenght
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

            lineColor: rootPlot.gridLineColor
            lineWidth: rootPlot.gridLineWidth

            lineColorSub:rootPlot.subGridLineColor
            lineWidthSub:rootPlot.subGridLineWidth

            numXlines:   rootPlot.xGridLines
            numYlines:   rootPlot.yGridLines
            numXlinesSub:rootPlot.xSubGridLines
            numYlinesSub:rootPlot.ySubGridLines
        }



        Plot2DStationary {
            id: plotter
            anchors.fill: parent
            anchors.margins: 2
            clip: true
            zoomR: zoomer.zoomR
            trackColors:rootPlot.plotColors
        }
        MCursorX
        {
            id:curTime
            min:2               //margini
            max:rCenter.width-2 //margini
            lineLength: rCenter.height
            vMax:plotter.xMax
            vMin:plotter.xMin
            colore:"green"
            anchors.bottom: rCenter.bottom
            defaultValue: rootPlot.timeCursor
            visible: enableTimeCursor
            popUp: "Time"
            deselectOnRelease: true
            onValueChanged: if(curTime.selected)rootPlot.currentTime=value
        }
        MMarker{
            id:mark
            anchors.fill: parent
            anchors.margins: 2
            items:rootPlot.markerItems
            vMax:plotter.xMax
            vMin:plotter.xMin
        }
        MZoomer{
            id:zoomer
            anchors.fill:parent
            anchors.margins: 2
            onClicked: parent.focus=true
            state: "idle"
            enabled: rootPlot.enableZoom
            zoomR: [
                parent.x,
                parent.y,
                parent.width,
                parent.height,
            ]
            zoomInc: 50

        }
        Keys.onPressed: {

            switch(event.key)
            {
            case Qt.Key_H:zoomer.state="wheeling h";break;
            case Qt.Key_Z:zoomer.state="zooming";break;
            case Qt.Key_V:zoomer.state="wheeling v";break;
            }

        }
        Keys.onReleased: zoomer.state="idle"

    }

}



//    MCursorY
//    {
//        min:rCenter.y
//        max:rCenter.y+rCenter.height
//        lineLength: rCenter.width
//        vMax:plotter.yMax
//        vMin:plotter.yMin
//        colore:"green"
//        anchors.left: rCenter.left
//    }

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
