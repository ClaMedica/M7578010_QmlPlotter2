import QtQuick 2.0
import QuickRealTimeGraph  1.0

Item {
    property alias server: plotter.server // server port
    property alias buffer: plotter.buffer // buffer index
    property alias running: plotter.running
    property alias updateInterval: plotter.updateInterval
    property alias mode: plotter.mode
    property alias xZoom: plotter.xZoom
    property alias yZoom: plotter.yZoom
    property color backgroundColor: Qt.rgba(0.1,0.1,0.1)
    property color borderColor: "black"
    property alias plotColors: plotter.trackColors

    function start() { plotter.start() }
    function stop() { plotter.stop() }

    Rectangle {
        id: bkgItem
        anchors.fill: parent
        color: backgroundColor
        border.color: borderColor
        border.width: 1

        Plot2D {
            id: plotter
            anchors.fill: parent
            anchors.margins: 2
            clip: true
        }

        PlotSubGrid2D{
            id: plotter_subGrid
            visible: true
            anchors.fill: parent
            anchors.margins: 2
            lineColor: Qt.rgba(0.2,0.2,0.2)
            lineWidth: 1
            numXlines: plotter_grid.numXlines
            numYlines: plotter_grid.numYlines
            stippleEn: false
            stippleFactor: 4
            clip: true
        }

        PlotGrid2D{
           id: plotter_grid
           anchors.fill: parent
           anchors.margins: 2
           lineColor: "white"
           lineWidth: 3
           stippleEn: false
           clip: true
        }
    }
}
