import QtQuick 2.0
import QuickRealTimeGraph  1.0

Rectangle {
    width: 360
    height: 360

    Component.onCompleted: {
        waveFormTester.start()
        plot.start()
    }

    WaveFormTest{
        id: waveFormTester
        type: WaveFormTest.EWAVEFORM_SINE
        samplingFrq: 10
        waveformFrq: 0.2
        amplitudine: 100
        offset: 0
    }

    QmlPlot2D{
        id: plot
        anchors.fill: parent

        //serverPort: waveFormTester.serverPort // server port
        //serverAddress: waveFormTester.serverAddress // server address
        running: false
        updateInterval: 20 //msec
        mode: Plot2D.XYMode
        samplingFrq: waveFormTester.samplingFrq
        xMax: 30000 //msec
        xMin: 0
        yMax: 200
        yMin: -200
        gridLineColor: Qt.rgba(1,1,1)
        gridLineWidth: 3
        subGridLineColor: Qt.rgba(0.2,0.2,0.2)
        subGridLineWidth: 1
        xGridLines: 4
        yGridLines: 9
        xSubGridLines: 1
        ySubGridLines: 1
        backgroundColor: Qt.rgba(0.1,0.1,0.1)
        borderColor: "black"
        //plotColors: plotter.trackColors

    }

    MouseArea {
        anchors.fill: parent
        onClicked: {
            Qt.quit();
        }
    }
}
