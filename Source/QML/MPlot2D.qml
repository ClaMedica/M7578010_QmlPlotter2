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

    property bool drawed:false

    property alias plotColors: plotter.trackColors
    property color backgroundColor: Qt.rgba(0.1,0.1,0.1)
    property color borderColor: "black"

    property alias gridLineColor: plotter_grid.lineColor
    property alias gridLineWidth: plotter_grid.lineWidth
    property alias subGridLineColor: plotter_grid.lineColorSub
    property alias subGridLineWidth: plotter_grid.lineWidthSub
    property alias xGridLines: plotter_grid.numXlines
    property alias yGridLines: plotter_grid.numYlines
    property alias xSubGridLines: plotter_grid.numXlinesSub
    property alias ySubGridLines: plotter_grid.numYlinesSub

    property alias xNotchLenght: xAxisNotches.height
    property alias yNotchLenght: yAxisNotches.width
    // X Axis General properties
    property alias xAxisLabelsFormat:             xAxisLabels.format
    property alias xAxisLabelsDecimalsMaj:        xAxisLabels.decimalsMaj
    property alias xAxisLabelsDecimalsMin:        xAxisLabels.decimalsMin
    property alias xAxisLabelsDateTimeformatMaj:  xAxisLabels.dateTimeformatMaj
    property alias xAxisLabelsDateTimeformatMin:  xAxisLabels.dateTimeformatMin
    //X Proprietà del testo Major
    property alias xAxisLabelsMajFontFamily:     xAxisLabels.fontMajFamily
    property alias xAxisLabelsMajFontColor:      xAxisLabels.fontMajColor
    property alias xAxisLabelsMajFontSize:       xAxisLabels.fontMajSize
    property alias xAxisLabelsMajTextDist:       xAxisLabels.textMajDist
    property alias xAxisLabelsMajTextVisible:    xAxisLabels.textMajVisible
    property alias xAxisLabelsMajOpacity:        xAxisLabels.opacityMaj
    //X Proprietà del testo Minor
    property alias xAxisLabelsMinFontFamily:     xAxisLabels.fontMinFamily
    property alias xAxisLabelsMinFontColor:      xAxisLabels.fontMinColor
    property alias xAxisLabelsMinFontSize:       xAxisLabels.fontMinSize
    property alias xAxisLabelsMinTextDist:       xAxisLabels.textMinDist
    property alias xAxisLabelsMinTextVisible:    xAxisLabels.textMinVisible
    property alias xAxisLabelsMinOpacity:        xAxisLabels.opacityMin
    // X Axis unit of measure
    property alias xAxisUnitOfMeasure:               xAxisLabels.unitOfMeasure
    property alias xAxisUnitOfMeasureVisible:        xAxisLabels.unitOfMeasureVisible
    property alias xAxisFontUOMFamily:               xAxisLabels.fontUOMFamily
    property alias xAxisFontUOMColor:                xAxisLabels.fontUOMColor
    property alias xAxisFontUOMSize:                 xAxisLabels.fontUOMSize
    property alias xAxisTextUOMDist:                 xAxisLabels.textUOMDist
    property alias xAxisOpacityUOM:                  xAxisLabels.opacityUOM
    property alias xAxisUnitOfMeasureRotation:       xAxisLabels.unitOfMeasureRotation
    // Y Axis General properties
    property alias yAxisLabelsFormat:             yAxisLabels.format
    property alias yAxisLabelsDecimalsMaj:        yAxisLabels.decimalsMaj
    property alias yAxisLabelsDecimalsMin:        yAxisLabels.decimalsMin
    property alias yAxisLabelsDateTimeformatMaj:  yAxisLabels.dateTimeformatMaj
    property alias yAxisLabelsDateTimeformatMin:  yAxisLabels.dateTimeformatMin
    //Y Proprietà del testo Major
    property alias yAxisLabelsMajFontFamily:     yAxisLabels.fontMajFamily
    property alias yAxisLabelsMajFontColor:      yAxisLabels.fontMajColor
    property alias yAxisLabelsMajFontSize:       yAxisLabels.fontMajSize
    property alias yAxisLabelsMajTextDist:       yAxisLabels.textMajDist
    property alias yAxisLabelsMajTextVisible:    yAxisLabels.textMajVisible
    property alias yAxisLabelsMajOpacity:        yAxisLabels.opacityMaj
    //Y Proprietà del testo Minor
    property alias yAxisLabelsMinFontFamily:     yAxisLabels.fontMinFamily
    property alias yAxisLabelsMinFontColor:      yAxisLabels.fontMinColor
    property alias yAxisLabelsMinFontSize:       yAxisLabels.fontMinSize
    property alias yAxisLabelsMinTextDist:       yAxisLabels.textMinDist
    property alias yAxisLabelsMinTextVisible:    yAxisLabels.textMinVisible
    property alias yAxisLabelsMinOpacity:        yAxisLabels.opacityMin
    // y Axis unit of measure
    property alias yAxisTnitOfMeasure:               yAxisLabels.unitOfMeasure
    property alias yAxisUnitOfMeasureVisible:        yAxisLabels.unitOfMeasureVisible
    property alias yAxisFontUOMFamily:               yAxisLabels.fontUOMFamily
    property alias yAxisFontUOMColor:                yAxisLabels.fontUOMColor
    property alias yAxisFontUOMSize:                 yAxisLabels.fontUOMSize
    property alias yAxisTextUOMDist:                 yAxisLabels.textUOMDist
    property alias yAxisOpacityUOM:                  yAxisLabels.opacityUOM
    property alias yAxisUnitOfMeasureRotation:       yAxisLabels.unitOfMeasureRotation

    property real topMargin: 100
    property real bottomMargin: 50
    property real leftMargin: 70
    property real rightMargin: 100

    property real zoomSpeed:300
    property alias markerItems:mark.items
    readonly property var markerRoles:mark.markerRoles
    property var nMark:mark.newmark
    property bool enableZoom: true

    id: rootPlot

    color: backgroundColor
    border.color: borderColor
    border.width: 1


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
    }

    PlotGrid2D{ //Y AXIS NOTECHES
        id: yAxisNotches
        visible: true
        anchors.top: rTopMargin.bottom
        anchors.bottom: rBottomMargin.top
        anchors.right: rCenter.left
        width: yNotchLenght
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
    }

    PlotGrid2D{ //X AXIS NOTECHES
        id: xAxisNotches
        visible: true
        anchors.top: rCenter.bottom
        anchors.right: rRightMargin.left
        anchors.left: rLeftMargin.right
        height: xNotchLenght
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
        color: backgroundColor

        anchors.bottom: rBottomMargin.top
        anchors.top: rTopMargin.bottom
        anchors.left: rLeftMargin.right
        anchors.right: rRightMargin.left

        PlotGrid2D{
            id: plotter_grid
            visible: true
            anchors.fill: parent
            anchors.margins:0

            lineColor: "white"
            lineWidth: 3
            stippleEn: false

            lineColorSub: Qt.rgba(0.2,0.2,0.2)
            lineWidthSub: 1
            stippleEnSub: false

            xMax: plotter.xMax
            xMin: plotter.xMin
            yMax: plotter.yMax
            yMin: plotter.yMin

            clip: true
        }

        Plot2DStationary {
            id: plotter
            anchors.fill: parent
            anchors.margins: 2
            clip: true
            zoomR: zoomer.zoomR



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

//    MCursorX
//    {
//        min:rCenter.x
//        max:rCenter.x+rCenter.width
//        lineLength: rCenter.height
//        vMax:plotter.xMax
//        vMin:plotter.xMin
//        colore:"yellow"
//        anchors.bottom: rCenter.bottom
//        value:0
//    }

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
