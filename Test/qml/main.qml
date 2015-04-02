import QtQuick 2.2
import MPlotModule  1.0

import QtQuick.Controls 1.3
import "../../../../UsefulOBJ/MComponents"
import "../../Source/QML"
import "../../Source/QML/Tools"

Rectangle {
    id: window
    width: 800
    height: 600
    color:"blue"




    Component.onCompleted: {
        //waveFormTester.start()

        plot.start()
        //timCheckTcp.start()
        tElapsed.start()
    }

    Timer{
        id: timCheckTcp
        interval: 2000
        repeat: true
        onTriggered:  plot.start()
    }

    Timer{
        property real elapsed:0
        property real min:0
        property real max:0
        id:tElapsed
        interval:100
        repeat:true
        onTriggered: {
            elapsed+=interval/1000;
            if(tElapsed.elapsed-plot.elapsed>max)
                max=tElapsed.elapsed-plot.elapsed
            if(tElapsed.elapsed-plot.elapsed<min)
                min=tElapsed.elapsed-plot.elapsed
        }
    }
/*
    WaveFormTest{
        id: waveFormTester
        samplingFrq: 2000
        //[enable, frq, amplitudine, offset, phase]
        waveformSin0: [true, 1.0, 200.0, 0.0, 0.0]
        waveformSin1: [true, 0.5, 100.0, 0.0, 0.0]
        waveformSin2: [true, 0.25, 50.0, 50.0, 0.0]
        waveformSin3: [true, 0.125, 50.0, -50.0, 0.0]
    }

*/

    MPlot2DRealTime{
        id: plot
        anchors.bottom: parent.bottom
        anchors.top: parent.top//rTopMargin.bottom
        anchors.left: parent.left
        anchors.right: parent.right

        mod.serverPort: 9000//waveFormTester.serverPort // server port
        mod.serverAddress:  "127.0.0.1"//waveFormTester.serverAddress // server address
        mod.running: false
        mod.updateInterval: 200 //MSEC
        mod.samplingFrq: 10//waveFormTester.samplingFrq
        mod.pageTime: 30

        mod.xAbsoluteMax: 30//sec
        mod.xAbsoluteMin: 0
        mod.yAbsoluteMax: 1000
        mod.yAbsoluteMin: 0

    }

    MMenuBar {
        id: mainMenu
        anchors.top: parent.top
        color: "transparent"
        height: parent.height
        width: parent.width
        opacity: 1
        theme: "red"
        items: [
                ["File","Open Audio","Open Exam","Salva","Back"],
                ["Add","Data to Plot","New Marker","New Definer"],
                ["Select Signal","To Analyze","To Play"],
                ["Analisys","Spectrum","Time Warping","Energy","Time Spectrum"],
                ["Player","Show Player Audio"],
                ["Plot","Load Settings"]
               ]
    }

    MGridView{
        anchors.centerIn: parent
        height: 200
        width: 200
        displayOnCreation: true
    }

    Text{

        id:testo
        text:tElapsed.elapsed-plot.elapsed+"\nmin: "+tElapsed.min+"\nmax: "+tElapsed.max+"\n"+plot.width
        font.bold: true
        font.pixelSize: 20
        color: "yellow"
        anchors.fill:parent
    }
}
