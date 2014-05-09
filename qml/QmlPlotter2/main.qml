import QtQuick 2.0
import QuickRealTimeGraph  1.0

Rectangle {
    id: window
    width: 560
    height: 560
/*
    Component.onCompleted: {
        waveFormTester.start()
        plot.start()
    }
*/
    DCursor{
        id:cursore
        width:600
        height:200
        y:100
        SequentialAnimation on x {
                    id: xAnim
                    // Animations on properties start running by default
                    running: true
                    loops: Animation.Infinite // The animation is set to loop indefinitely
                    NumberAnimation { from: 0; to: 200; duration: 2000; easing.type: Easing.OutBounce }
                    NumberAnimation { from: 200; to: 0; duration: 500; easing.type: Easing.InOutQuad }
                    PauseAnimation { duration: 250 } // This puts a bit of time between the loop
                }

        orientation: true
        value: 1
    }
/*
    WaveFormTest{
        id: waveFormTester
        samplingFrq: 5000
                    //[enable, frq, amplitudine, offset, phase]
        waveformSin0: [true, 1.0, 200.0, 0.0, 0.0]
        waveformSin1: [true, 0.5, 100.0, 0.0, 0.0]
        waveformSin2: [true, 0.25, 50.0, 50.0, 0.0]
        waveformSin3: [true, 0.125, 50.0, -50.0, 0.0]
    }
    */
    /*Rectangle{
        id: rTopMargin
        height: 30
        anchors.bottom: plot.top
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right

        Text{
            anchors.fill: parent
            text: plot.time
        }
    }*/
/*
    QmlPlot2DRealTime{
        id: plot
        anchors.bottom: parent.bottom
        anchors.top: parent.top//rTopMargin.bottom
        anchors.left: parent.left
        anchors.right: parent.right

        serverPort: waveFormTester.serverPort // server port
        serverAddress: waveFormTester.serverAddress // server address
        running: false
        updateInterval: 100 //msec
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
        ySubGridLines: 4
        xNotchLenght: 5
        yNotchLenght: 5

        backgroundColor: Qt.rgba(0.1,0.1,0.1)
        borderColor: "black"
        plotColors: ["red", "blue", "green", "yellow"]

        topMargin: 50
        bottomMargin: 50
        leftMargin: 60
        rightMargin: 50
    }
*/
    /*MouseArea {
        anchors.fill: parent
        onClicked: {
            Qt.quit();
        }
    }*/
}
