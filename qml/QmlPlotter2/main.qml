import QtQuick 2.2
import QtQuick.Window 2.1
import QuickRealTimeGraph  1.0

Rectangle{
    id:window
    width: 800
    height: 600

    Component.onCompleted: {
        waveFormTester.start()
        plot.start()
    }

    WaveFormTest{
        id: waveFormTester
        type: WaveFormTest.EWAVEFORM_SINE
        samplingFrq: 20000
        waveformFrq: 1
        amplitudine: 200
        offset: 0
    }
    Rectangle{
        id: header
        height: window.height/15
        anchors.bottom: plot.top
        anchors.top: window.top
        anchors.left: window.left
        anchors.right: window.right

        Text{
            anchors.fill: parent
            text: plot.time
        }
    }

    QmlPlot2D{
        id: plot
        anchors.bottom: parent.bottom
        anchors.top: header.bottom
        anchors.left: parent.left
        anchors.right: parent.right

        serverPort: waveFormTester.serverPort // server port
        serverAddress: waveFormTester.serverAddress // server address
        running: false
        updateInterval: 200 //msec
        mode: Plot2D.XYMode
        samplingFrq: waveFormTester.samplingFrq
        xMax: 30//sec
        xMin: 0
        pageTime: 30//sec
        yMax: 200
        yMin: -200
        gridLineColor: Qt.rgba(1,1,1)
        gridLineWidth: 3
        subGridLineColor: Qt.rgba(0.2,0.2,0.2)
        subGridLineWidth: 1
        xGridLines: 4
        yGridLines: 4
        xSubGridLines: 2
        ySubGridLines: 2
        backgroundColor: Qt.rgba(0.1,0.1,0.1)
        borderColor: "black"
        topMargin: window.height/15
        bottomMargin: window.height/15
        leftMargin: window.width/15
        rightMargin: window.width/15
       // plotColors:  {var s = "red"}

    }

    MouseArea {
        anchors.fill: parent
        onClicked: {
            Qt.quit();
        }
    }

}
