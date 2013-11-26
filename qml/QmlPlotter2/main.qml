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
        samplingFrq: 10000
        waveformFrq: 1
        amplitudine: 200
        offset: 0
    }
    Rectangle{
        id: rightMargin
        height: 30
        anchors.bottom: plot.top
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right

        Text{
            anchors.fill: parent
            text: plot.time
        }
    }

    QmlPlot2D{
        id: plot
        anchors.bottom: parent.bottom
        anchors.top: rightMargin.bottom
        anchors.left: parent.left
        anchors.right: parent.right

        serverPort: waveFormTester.serverPort // server port
        serverAddress: waveFormTester.serverAddress // server address
        running: false
        updateInterval: 100 //msec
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
        yGridLines: 9
        xSubGridLines: 1
        ySubGridLines: 1
        backgroundColor: Qt.rgba(0.1,0.1,0.1)
        borderColor: "black"
       // plotColors:  {var s = "red"}

    }

    MouseArea {
        anchors.fill: parent
        onClicked: {
            Qt.quit();
        }
    }
}
