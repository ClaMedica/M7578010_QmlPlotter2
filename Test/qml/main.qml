import QtQuick 2.0
import MPlotModule  1.0
import QtQuick.Controls 1.1
import "../../Source/QML"
import "../../Source/QML/Tools"

import QuickRealTimeGraph 1.0

Rectangle {
    id: window
    width: 800
    height: 600
    color:"blue"

   /* MPlot2D {
        id: plot
        anchors.fill:parent

        height: window.height - 30

        xMax: 30 //sec
        xMin: 0
        yMax: 200
        yMin: -200

        plotColors: ["red", "blue", "green", "yellow"]
        backgroundColor: Qt.rgba(0.1, 0.1, 0.1)
        borderColor: "black"

        gridLineColor: Qt.rgba(1, 1, 1)
        gridLineWidth: 3
        subGridLineColor: Qt.rgba(0.2, 0.2, 0.2)
        subGridLineWidth: 1
        xGridLines: 4
        yGridLines: 9
        xSubGridLines: 1
        ySubGridLines: 4

        xNotchLenght: 5
        yNotchLenght: 5
        // X Axis General properties
        xAxisLabelsFormat: AxisSettings.EFORMAT_TIME
        xAxisLabelsDecimalsMaj: 0
        xAxisLabelsDecimalsMin: 0
        xAxisLabelsDateTimeformatMaj: "mm:ss.zzz"
        xAxisLabelsDateTimeformatMin: "ss.zzz"
        //X Proprietà del testo Major
        xAxisLabelsMajFontFamily: "ubuntu"
        xAxisLabelsMajFontColor: "white"
        xAxisLabelsMajFontSize: 12
        xAxisLabelsMajTextDist: 5
        xAxisLabelsMajTextVisible: true
        xAxisLabelsMajOpacity: 1.0
        //X Proprietà del testo Minor
        xAxisLabelsMinFontFamily: "ubuntu"
        xAxisLabelsMinFontColor: Qt.rgba(0.5, 0.5, 0.5)
        xAxisLabelsMinFontSize: 10
        xAxisLabelsMinTextDist: 2
        xAxisLabelsMinTextVisible: true
        xAxisLabelsMinOpacity: 1.0
        // X Axis unit of measure
        xAxisUnitOfMeasure: "[mm:ss.zzz]"
        xAxisUnitOfMeasureVisible: true
        xAxisFontUOMFamily: "ubuntu"
        xAxisFontUOMColor: Qt.rgba(0.8, 0.8, 0.8)
        xAxisFontUOMSize: 14
        xAxisTextUOMDist: 10
        xAxisOpacityUOM: 1.0
        xAxisUnitOfMeasureRotation: 0
        // Y Axis General properties
        yAxisLabelsFormat: AxisSettings.EFORMAT_FLOAT
        yAxisLabelsDecimalsMaj: 1
        yAxisLabelsDecimalsMin: 2
        yAxisLabelsDateTimeformatMaj: ""
        yAxisLabelsDateTimeformatMin: ""
        //Y Proprietà del testo Major
        yAxisLabelsMajFontFamily: "ubuntu"
        yAxisLabelsMajFontColor: "white"
        yAxisLabelsMajFontSize: 12
        yAxisLabelsMajTextDist: 5
        yAxisLabelsMajTextVisible: true
        yAxisLabelsMajOpacity: 1.0
        //Y Proprietà del testo Minor
        yAxisLabelsMinFontFamily: "ubuntu"
        yAxisLabelsMinFontColor: Qt.rgba(0.5, 0.5, 0.5)
        yAxisLabelsMinFontSize: 10
        yAxisLabelsMinTextDist: 2
        yAxisLabelsMinTextVisible: true
        yAxisLabelsMinOpacity: 1.0
        // y Axis unit of measure
        yAxisTnitOfMeasure: "[unit]"
        yAxisUnitOfMeasureVisible: true
        yAxisFontUOMFamily: "ubuntu"
        yAxisFontUOMColor: Qt.rgba(0.8, 0.8, 0.8)
        yAxisFontUOMSize: 14
        yAxisTextUOMDist: 5
        yAxisOpacityUOM: 1.0
        yAxisUnitOfMeasureRotation: -90

        topMargin: 50
        bottomMargin: 60
        leftMargin: 70
        rightMargin: 100
    }

    MTrack{
        id:pippo
    }

    Button{
    onClicked: plot.draw(pippo.simulate())
    }


    Cursor{
        id:h1
        ori:"Y"
        posY:300
        min:200
        max:400
        lineW:100
        anchors.left:window.left
        //anchors.bottom:window.bottom
        numero:1
        opacity: 1
        vMax: 200
        vMin: -200
    }
*/



    Component.onCompleted: {
        waveFormTester.start()
        plot.start()
    }



    WaveFormTest{
        id: waveFormTester
        samplingFrq: 5000
        //[enable, frq, amplitudine, offset, phase]
        waveformSin0: [true, 1.0, 200.0, 0.0, 0.0]
        waveformSin1: [true, 0.5, 100.0, 0.0, 0.0]
        waveformSin2: [true, 0.25, 50.0, 50.0, 0.0]
        waveformSin3: [true, 0.125, 50.0, -50.0, 0.0]
    }


    QmlPlot2DRealTime{
        id: plot
        anchors.bottom: parent.bottom
        anchors.top: parent.top//rTopMargin.bottom
        anchors.left: parent.left
        anchors.right: parent.right

        serverPort: waveFormTester.serverPort // server port
        serverAddress: waveFormTester.serverAddress // server address
        running: false
        updateInterval: 100 //MSEC
        samplingFrq: waveFormTester.samplingFrq
        pageTime: 50

        xMax: 30//sec
        xMin: 0
        yMax: 200
        yMin: -200

        plotColors: ["red", "blue", "green", "yellow"]
        backgroundColor: Qt.rgba(0.1,0.1,0.1)
        borderColor: "black"

        gridLineColor: Qt.rgba(1,1,1)
        gridLineWidth: 3
        subGridLineColor: Qt.rgba(0.2,0.2,0.2)
        subGridLineWidth: 1
        xGridLines: 4
        yGridLines: 9
        xSubGridLines: 1
        ySubGridLines: 4

        xNotchLenght: 5
        yNotchLenght: 5
        // X Axis General properties
        xAxisLabelsFormat:             AxisSettings.EFORMAT_TIME
        xAxisLabelsDecimalsMaj:        0
        xAxisLabelsDecimalsMin:        0
        xAxisLabelsDateTimeformatMaj:  "mm:ss.zzz"
        xAxisLabelsDateTimeformatMin:  "ss.zzz"
        //X Proprietà del testo Major
        xAxisLabelsMajFontFamily:     "ubuntu"
        xAxisLabelsMajFontColor:      "white"
        xAxisLabelsMajFontSize:       12
        xAxisLabelsMajTextDist:       5
        xAxisLabelsMajTextVisible:    true
        xAxisLabelsMajOpacity:        1.0
        //X Proprietà del testo Minor
        xAxisLabelsMinFontFamily:     "ubuntu"
        xAxisLabelsMinFontColor:      Qt.rgba(0.5,0.5,0.5)
        xAxisLabelsMinFontSize:       10
        xAxisLabelsMinTextDist:       2
        xAxisLabelsMinTextVisible:    true
        xAxisLabelsMinOpacity:        1.0
        // X Axis unit of measure
        xAxisUnitOfMeasure:               "[mm:ss.zzz]"
        xAxisUnitOfMeasureVisible:        true
        xAxisFontUOMFamily:               "ubuntu"
        xAxisFontUOMColor:                Qt.rgba(0.8,0.8,0.8)
        xAxisFontUOMSize:                 14
        xAxisTextUOMDist:                 10
        xAxisOpacityUOM:                  1.0
        xAxisUnitOfMeasureRotation:       0
        // Y Axis General properties
        yAxisLabelsFormat:             AxisSettings.EFORMAT_FLOAT
        yAxisLabelsDecimalsMaj:        1
        yAxisLabelsDecimalsMin:        2
        yAxisLabelsDateTimeformatMaj:  ""
        yAxisLabelsDateTimeformatMin:  ""
        //Y Proprietà del testo Major
        yAxisLabelsMajFontFamily:     "ubuntu"
        yAxisLabelsMajFontColor:      "white"
        yAxisLabelsMajFontSize:       12
        yAxisLabelsMajTextDist:       5
        yAxisLabelsMajTextVisible:    true
        yAxisLabelsMajOpacity:        1.0
        //Y Proprietà del testo Minor
        yAxisLabelsMinFontFamily:     "ubuntu"
        yAxisLabelsMinFontColor:      Qt.rgba(0.5,0.5,0.5)
        yAxisLabelsMinFontSize:       10
        yAxisLabelsMinTextDist:       2
        yAxisLabelsMinTextVisible:    true
        yAxisLabelsMinOpacity:        1.0
        // y Axis unit of measure
        yAxisTnitOfMeasure:           "[unit]"
        yAxisUnitOfMeasureVisible:    true
        yAxisFontUOMFamily:           "ubuntu"
        yAxisFontUOMColor:            Qt.rgba(0.8,0.8,0.8)
        yAxisFontUOMSize:             14
        yAxisTextUOMDist:             5
        yAxisOpacityUOM:              1.0
        yAxisUnitOfMeasureRotation:   -90

        topMargin: 50
        bottomMargin: 60
        leftMargin: 70
        rightMargin: 100


    }
}
