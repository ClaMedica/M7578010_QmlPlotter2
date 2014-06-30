import QtQuick 2.0
import MPlotModule 1.0
import "Tools"
//da decommentare per debug con Test
//import QuickRealTimeGraph 1.0
Rectangle {

    property real xMax: xMaxS
    property real xMin: xMinS
    property real yMax: yMaxS
    property real yMin: yMinS

    property real xMaxS: 10
    property real xMinS: 0
    property real yMaxS: 2
    property real yMinS: -2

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

    id: bkgItem

    color: backgroundColor
    border.color: borderColor
    border.width: 1

    Behavior on xMin {NumberAnimation { duration: zoomer.state==="moving"?0:zoomSpeed }}
    Behavior on xMax {NumberAnimation { duration: zoomer.state==="moving"?0:zoomSpeed }}
    Behavior on yMin {NumberAnimation { duration: zoomer.state==="moving"?0:zoomSpeed }}
    Behavior on yMax {NumberAnimation { duration: zoomer.state==="moving"?0:zoomSpeed }}

    onXMaxSChanged: xMax=xMaxS
    onXMinSChanged: xMin=xMinS
    onYMaxSChanged: yMax=yMaxS
    onYMinSChanged: yMin=yMinS

    function draw(a)
    {
        plotter.drawP(a)
        drawed=true
    }

    Rectangle{
        id: rRightMargin
        color: "transparent"
        width: rightMargin
        anchors.top: bkgItem.top
        anchors.bottom: bkgItem.bottom
        anchors.right: bkgItem.right
    }

    Rectangle{
        id: rTopMargin
        color: "transparent"
        height: topMargin
        anchors.top: bkgItem.top
        anchors.left: bkgItem.left
        anchors.right: bkgItem.right
    }

    Rectangle{
        id: rLeftMargin
        color: "transparent"
        width: leftMargin
        anchors.bottom: bkgItem.bottom
        anchors.top: bkgItem.top
        anchors.left: bkgItem.left

    }

    Rectangle{
        id: rBottomMargin
        color: "transparent"
        height: bottomMargin
        anchors.bottom: bkgItem.bottom
        anchors.left: bkgItem.left
        anchors.right: bkgItem.right
    }

    DVAxes{ //Y AXIS LABELS
        id: yAxisLabels
        anchors.bottom: parent.bottom
        anchors.top: parent.top
        anchors.right: yAxisNotches.left
        anchors.left: parent.left
        major:yGridLines
        minor:ySubGridLines
        max:bkgItem.yMax
        min:bkgItem.yMin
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
        yMax: bkgItem.yMax
        yMin: bkgItem.yMin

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
        max: bkgItem.xMax
        min: bkgItem.xMin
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

        xMax: bkgItem.xMax
        xMin: bkgItem.xMin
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

            xMax: bkgItem.xMax
            xMin: bkgItem.xMin
            yMax: bkgItem.yMax
            yMin: bkgItem.yMin

            clip: true
        }

        Plot2DStationary {
            id: plotter
            anchors.fill: parent
            anchors.margins: 2
            clip: true
            xMax: bkgItem.xMax
            xMin: bkgItem.xMin
            yMax: bkgItem.yMax
            yMin: bkgItem.yMin
        }
        MZoomer{
            id:zoomer
            anchors.fill:rCenter
            onZoom: {
                var xSpan=bkgItem.xMax-bkgItem.xMin
                var ySpan=bkgItem.yMax-bkgItem.yMin                
                var nxMin=(xOri/rCenter.width)*(xSpan)+bkgItem.xMin
                var nxMax=((xOri+wRecZ)/rCenter.width)*(xSpan)+bkgItem.xMin
                //le y vanno al contrario
                var nyMax=(1-yOri/rCenter.height)*(ySpan)+bkgItem.yMin
                var nyMin=(1-(yOri+hRecZ)/rCenter.height)*(ySpan)+bkgItem.yMin

                bkgItem.xMax=nxMax<=xMaxS?nxMax:xMaxS
                bkgItem.xMin=nxMin>=xMinS?nxMin:xMinS
                bkgItem.yMax=nyMax<=yMaxS?nyMax:yMaxS
                bkgItem.yMin=nyMin>=yMinS?nyMin:yMinS
            }
            onMove: {
                var xSpan=bkgItem.xMax-bkgItem.xMin
                var ySpan=bkgItem.yMax-bkgItem.yMin
                var nxMin=(xOri/rCenter.width)*(xSpan)+bkgItem.xMin
                var nxMax=((xOri+wRecZ)/rCenter.width)*(xSpan)+bkgItem.xMin
                //le y vanno al contrario
                var nyMax=(1-yOri/rCenter.height)*(ySpan)+bkgItem.yMin
                var nyMin=(1-(yOri+hRecZ)/rCenter.height)*(ySpan)+bkgItem.yMin
                if(nxMax<=xMaxS && nxMin>=xMinS)
                {
                bkgItem.xMax=nxMax<=xMaxS?nxMax:xMaxS
                bkgItem.xMin=nxMin>=xMinS?nxMin:xMinS
                }
                if(nyMax<=yMaxS && nyMin>=yMinS)
                {
                bkgItem.yMax=nyMax<=yMaxS?nyMax:yMaxS
                bkgItem.yMin=nyMin>=yMinS?nyMin:yMinS
                }

            }

            onZoomWheelM:{
                var xSpan=bkgItem.xMax-bkgItem.xMin
                var ySpan=bkgItem.yMax-bkgItem.yMin

                var nxMax=bkgItem.xMax+xSpan/10
                var nxMin=bkgItem.xMin-xSpan/10
                var nyMax=bkgItem.yMax+ySpan/10
                var nyMin=bkgItem.yMin-ySpan/10

                bkgItem.xMax=nxMax<xMaxS?nxMax:xMaxS
                bkgItem.xMin=nxMin>xMinS?nxMin:xMinS
                bkgItem.yMax=nyMax<yMaxS?nyMax:yMaxS
                bkgItem.yMin=nyMin>yMinS?nyMin:yMinS

            }
            onZoomWheelP:{
                var xSpan=bkgItem.xMax-bkgItem.xMin
                var ySpan=bkgItem.yMax-bkgItem.yMin

                var nxMax=bkgItem.xMax-xSpan/10
                var nxMin=bkgItem.xMin+xSpan/10
                var nyMax=bkgItem.yMax-ySpan/10
                var nyMin=bkgItem.yMin+ySpan/10

                bkgItem.xMax=nxMax<xMaxS?nxMax:xMaxS
                bkgItem.xMin=nxMin>xMinS?nxMin:xMinS
                bkgItem.yMax=nyMax<yMaxS?nyMax:yMaxS
                bkgItem.yMin=nyMin>yMinS?nyMin:yMinS
            }

            onClicked: rCenter.focus=true
        }
        Keys.onPressed: {
            console.log(event.key)
            switch(event.key)
            {
            case Qt.Key_Z:zoomer.state="zooming";break;
            }

        }

    }
    


    MCursorX
    {
        min:rCenter.x
        max:rCenter.x+rCenter.width
        lineW: rCenter.height
        vMax:bkgItem.xMax
        vMin:bkgItem.xMin
        colore:"yellow"
        anchors.bottom: rCenter.bottom
        value: 2
    }

//    MCursorY
//    {
//        min:rCenter.y
//        max:rCenter.y+rCenter.height
//        lineW: rCenter.width
//        vMax:bkgItem.yMax
//        vMin:bkgItem.yMin
//        colore:"green"
//        anchors.left: rCenter.left
//    }

//    MXYCursor{
//        id:v1

//        dragXmin: 0
//        dragXmax: 100
//        dragYmin: rCenter.y
//        dragYmax: rCenter.y+rCenter.height

//        lineWX:rCenter.height
//        lineWY:rCenter.width

//        vMaxX: bkgItem.xMax
//        vMinX: bkgItem.xMin
//        vMaxY: bkgItem.yMax
//        vMinY: bkgItem.yMin
//        colore:"red"
        
//        anchors.bottom: rCenter.bottom
//        anchors.left: rCenter.left
//        valueX: 6
//        valueY: 1
//    }
    






}
