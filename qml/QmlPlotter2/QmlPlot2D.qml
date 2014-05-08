import QtQuick 2.0
import QuickRealTimeGraph  1.0

Item {
    property alias serverPort: plotter.serverPort // server port
    property alias serverAddress: plotter.serverAddress // server address
    property alias running: plotter.running
    property alias updateInterval: plotter.updateInterval
    property alias samplingFrq: plotter.samplingFrq
    property alias xMax: plotter.xMax
    property alias xMin: plotter.xMin
    property alias pageTime: plotter.pageTime
    property alias yMax: plotter.yMax
    property alias yMin: plotter.yMin
    property alias time: plotter.time
    property alias gridLineColor: plotter_grid.lineColor
    property alias gridLineWidth: plotter_grid.lineWidth
    property alias subGridLineColor: plotter_subGrid.lineColor
    property alias subGridLineWidth: plotter_subGrid.lineWidth
    property alias xGridLines: plotter_grid.numXlines
    property alias yGridLines: plotter_grid.numYlines
    property alias xSubGridLines: plotter_subGrid.numXsubLines
    property alias ySubGridLines: plotter_subGrid.numYsubLines
    property color backgroundColor: Qt.rgba(0.1,0.1,0.1)
    property color borderColor: "black"
    property alias plotColors: plotter.trackColors
    property real topMargin: 50
    property real bottomMargin: 50
    property int leftMargin: 50
    property real rightMargin: 50

    function start() { plotter.start() }
    function stop() { plotter.stop() }

    Rectangle {
        id: bkgItem
        anchors.fill: parent
        color: backgroundColor
        border.color: borderColor
        border.width: 1

        Rectangle{
            id: rRightMargin
            color: "transparent"
            width: rightMargin
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            anchors.right: parent.right
        }

        Rectangle{
            id: rTopMargin
            color: "transparent"
            height: topMargin
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
        }

        Rectangle{
            id: rLeftMargin
            color: "transparent"
            width: leftMargin
            anchors.bottom: parent.bottom
            anchors.top: parent.top
            anchors.left: parent.left

            DVAxes{
                anchors.bottom: parent.bottom
                anchors.top: parent.top
                anchors.right: parent.right
                anchors.left: parent.left
                mayor:yGridLines
                minor:ySubGridLines
                max:plotter.yMax
                min:plotter.yMin
            }
        }

        Rectangle{
            id: rBottomMargin
            color: "transparent"
            height: bottomMargin
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            DHAxes{
                anchors.fill:rBottomMargin
                mayor:xGridLines
                minor:xSubGridLines
                max: (plotter.time > plotter.pageTime) ? plotter.time : plotter.pageTime
                min: (plotter.time > plotter.pageTime) ? plotter.time - plotter.pageTime : 0
            }
        }

        Rectangle{
            id: rCenter
            color: backgroundColor
            anchors.bottom: rBottomMargin.top
            anchors.top: rTopMargin.bottom
            anchors.left: rLeftMargin.right
            anchors.right: rRightMargin.left

            PlotSubGrid2D{
                id: plotter_subGrid
                visible: (true && plotter_grid.visible)
                anchors.fill: parent
                anchors.margins: 2
                lineColor: Qt.rgba(0.2,0.2,0.2)
                lineWidth: 1
                xMax: plotter.xMax
                xMin: plotter.xMin
                yMax: plotter.yMax
                yMin: plotter.yMin
                numXlines: plotter_grid.numXlines
                numYlines: plotter_grid.numYlines
                stippleEn: false
                stippleFactor: 4
                clip: true
            }

            PlotGrid2D{
               id: plotter_grid
               visible: true
               anchors.fill: parent
               anchors.margins:2
               lineColor: "white"
               lineWidth: 3
               xMax: plotter.xMax
               xMin: plotter.xMin
               yMax: plotter.yMax
               yMin: plotter.yMin
               stippleEn: false
               clip: true

            }

            Plot2DRealTime {
                id: plotter
                anchors.fill: parent
                anchors.margins: 2
                clip: true
            }
        }
    }
}
