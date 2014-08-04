import QtQuick 2.0
import MPlotModule  1.0
import QtQuick.Controls 1.1
import "../../Source/QML"
import "../../Source/QML/Tools"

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
        xALFormat: AxisSettings.EFORMAT_TIME
        xALDecimalsMaj: 0
        xALDecimalsMin: 0
        xALDateTimeformatMaj: "mm:ss.zzz"
        xALDateTimeformatMin: "ss.zzz"
        //X Proprietà del testo Major
        xALMajFontFamily: "ubuntu"
        xALMajFontColor: "white"
        xALMajFontSize: 12
        xALMajTextDist: 5
        xALMajTextVisible: true
        xALMajOpacity: 1.0
        //X Proprietà del testo Minor
        xALMinFontFamily: "ubuntu"
        xALMinFontColor: Qt.rgba(0.5, 0.5, 0.5)
        xALMinFontSize: 10
        xALMinTextDist: 2
        xALMinTextVisible: true
        xALMinOpacity: 1.0
        // X Axis unit of measure
        xAUOM: "[mm:ss.zzz]"
        xAUOMVisible: true
        xAFontUOMFamily: "ubuntu"
        xAFontUOMColor: Qt.rgba(0.8, 0.8, 0.8)
        xAFontUOMSize: 14
        xAxisTextUOMDist: 10
        xAxisOpacityUOM: 1.0
        xAUOMRotation: 0
        // Y Axis General properties
        yALFormat: AxisSettings.EFORMAT_FLOAT
        yALDecimalsMaj: 1
        yALDecimalsMin: 2
        yALDateTimeformatMaj: ""
        yALDateTimeformatMin: ""
        //Y Proprietà del testo Major
        yALMajFontFamily: "ubuntu"
        yALMajFontColor: "white"
        yALMajFontSize: 12
        yALMajTextDist: 5
        yALMajTextVisible: true
        yALMajOpacity: 1.0
        //Y Proprietà del testo Minor
        yALMinFontFamily: "ubuntu"
        yALMinFontColor: Qt.rgba(0.5, 0.5, 0.5)
        yALMinFontSize: 10
        yALMinTextDist: 2
        yALMinTextVisible: true
        yALMinOpacity: 1.0
        // y Axis unit of measure
        yAxisTnitOfMeasure: "[unit]"
        yAUOMVisible: true
        yAFontUOMFamily: "ubuntu"
        yAFontUOMColor: Qt.rgba(0.8, 0.8, 0.8)
        yAFontUOMSize: 14
        yAxisTextUOMDist: 5
        yAxisOpacityUOM: 1.0
        yAUOMRotation: -90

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
        //waveFormTester.start()
        plot.enableTrack(2, false)
        plot.enableTrack(3, false)
        plot.start()
        timCheckTcp.start()
    }

    Timer{
        id: timCheckTcp
        interval: 2000
        repeat: true
        onTriggered:  plot.start()
    }


    /*WaveFormTest{
        id: waveFormTester
        samplingFrq: 5000
        //[enable, frq, amplitudine, offset, phase]
        waveformSin0: [true, 1.0, 200.0, 0.0, 0.0]
        waveformSin1: [true, 0.5, 100.0, 0.0, 0.0]
        waveformSin2: [true, 0.25, 50.0, 50.0, 0.0]
        waveformSin3: [true, 0.125, 50.0, -50.0, 0.0]
    }*/


    MPlot2DRealTime{
        id: plot
        anchors.bottom: parent.bottom
        anchors.top: parent.top//rTopMargin.bottom
        anchors.left: parent.left
        anchors.right: parent.right

        mod.serverPort: 9000 //waveFormTester.serverPort // server port
        mod.serverAddress: "127.0.0.1" // waveFormTester.serverAddress // server address
        mod.running: false
        mod.updateInterval: 100 //MSEC
        mod.samplingFrq: 2000//waveFormTester.samplingFrq
        mod.pageTime: 60

        mod.xAbsoluteMax: 60//sec
        mod.xAbsoluteMin: 0
        mod.yAbsoluteMax: 20000
        mod.yAbsoluteMin: 0

        mod.plotColors: ["red", "blue", "green", "yellow"]
        mod.backgroundColor: Qt.rgba(0.1,0.1,0.1)
        mod.borderColor: "black"

        mod.gridLineColor: Qt.rgba(1,1,1)
        mod.gridLineWidth: 3
        mod.subGridLineColor: Qt.rgba(0.2,0.2,0.2)
        mod.subGridLineWidth: 1
        mod.xGridLines: 4
        mod.yGridLines: 9
        mod.xSubGridLines: 1
        mod.ySubGridLines: 4

        mod.xNotchLenght: 5
        mod.yNotchLenght: 5
        // X Axis General properties
        mod.xALFormat:             AxisSettings.EFORMAT_TIME
        mod.xALDecimalsMaj:        0
        mod.xALDecimalsMin:        0
        mod.xALDateTimeformatMaj:  "mm:ss.zzz"
        mod.xALDateTimeformatMin:  "ss.zzz"
        //X Proprietà del testo Major
        mod.xALMajFontFamily:     "ubuntu"
        mod.xALMajFontColor:      "white"
        mod.xALMajFontSize:       12
        mod.xALMajTextDist:       5
        mod.xALMajTextVisible:    true
        mod.xALMajOpacity:        1.0
        //X Proprietà del testo Minor
        mod.xALMinFontFamily:     "ubuntu"
        mod.xALMinFontColor:      Qt.rgba(0.5,0.5,0.5)
        mod.xALMinFontSize:       10
        mod.xALMinTextDist:       2
        mod.xALMinTextVisible:    true
        mod.xALMinOpacity:        1.0
        // X Axis unit of measure
        mod.xAUOM:               "[mm:ss.zzz]"
        mod.xAUOMVisible:        true
        mod.xAFontUOMFamily:     "ubuntu"
        mod.xAFontUOMColor:                Qt.rgba(0.8,0.8,0.8)
        mod.xAFontUOMSize:                 14
        mod.xATextUOMDist:                 10
        mod.xAOpacityUOM:                  1.0
        mod.xAUOMRotation:       0
        // Y Axis General properties
        mod.yALFormat:             AxisSettings.EFORMAT_FLOAT
        mod.yALDecimalsMaj:        1
        mod.yALDecimalsMin:        2
        mod.yALDateTimeformatMaj:  ""
        mod.yALDateTimeformatMin:  ""
        //Y Proprietà del testo Major
        mod.yALMajFontFamily:     "ubuntu"
        mod.yALMajFontColor:      "white"
        mod.yALMajFontSize:       12
        mod.yALMajTextDist:       5
        mod.yALMajTextVisible:    true
        mod.yALMajOpacity:        1.0
        //Y Proprietà del testo Minor
        mod.yALMinFontFamily:     "ubuntu"
        mod.yALMinFontColor:      Qt.rgba(0.5,0.5,0.5)
        mod.yALMinFontSize:       10
        mod.yALMinTextDist:       2
        mod.yALMinTextVisible:    true
        mod.yALMinOpacity:        1.0
        // y Axis unit of measure
        mod.yAUOM:           "[unit]"
        mod.yAUOMVisible:    true
        mod.yAFontUOMFamily:           "ubuntu"
        mod.yAFontUOMColor:            Qt.rgba(0.8,0.8,0.8)
        mod.yAFontUOMSize:             14
        mod.yATextUOMDist:             5
        mod.yAOpacityUOM:              1.0
        mod.yAUOMRotation:   -90

        mod.topMargin: 50
        mod.bottomMargin: 60
        mod.leftMargin: 70
        mod.rightMargin: 100

    }
}
