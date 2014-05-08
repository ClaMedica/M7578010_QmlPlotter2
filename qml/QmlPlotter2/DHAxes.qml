import QtQuick 2.2


Rectangle {
    id:asse

    property int    mayor:          3
    property int    minor:          3
    property real   max:            10
    property real   min:            0

    property int    decimalsMaj:       1
    property int    decimalsMin:       1

    //Proprietà del testo Major
    property string fontMajFamily:     "ubuntu"
    property color  fontMajColor:      "white"
    property int    fontMajSize:       12
    //Proprietà del testo Minor
    property string fontMinFamily:     "ubuntu"
    property color  fontMinColor:      "white"
    property int    fontMinSize:       12
    //Proprietà della tacchetta Major
    property int    notchMajThikness:  3           //spessore della tacca
    property color  notchMajColor:     "white"     //colore tacca
    property int    notchMajLength:    10
    property int    textMajDist:       10
    property bool   textMajVisible:    true
    property bool   notchesMajVisible: true
    property real   opacityMaj:        1.0
    //Proprietà della tacchetta Minor
    property int    notchMinThikness:  3           //spessore della tacca
    property color  notchMinColor:     "white"     //colore tacca
    property int    notchMinLength:    10
    property int    textMinDist:       10
    property bool   textMinVisible:    true
    property bool   notchesMinVisible: true
    property real   opacityMin:        1.0

    //Proprietà dell'oggetto
    color:"transparent"

    function numNotches() { return asse.mayor+asse.minor*(asse.mayor-1)}
    function axesEffectiveWidth(){return asse.width-topMargin-bottomMargin}

    Row{
        id:row
        anchors.horizontalCenter: parent.horizontalCenter
        Repeater{
            model:numNotches()
            Rectangle{
                id:sample
                color:"transparent"
                width: axesEffectiveWidth()/(numNotches()-1) -1
                height: asse.height
                Rectangle{
                    id:tacca
                    anchors.horizontalCenter: sample.horizontalCenter
                    anchors.top:sample.top
                    height:notchMajLength
                    width:notchMajThikness
                    color:"transparent"//notchMajColor
                }
                Rectangle{
                    id:spacer
                    anchors.horizontalCenter: sample.horizontalCenter
                    anchors.top:tacca.bottom
                    height:textMajDist
                    width:notchMajThikness
                    color:"transparent"
                }
                Text{
                    id:testo
                    anchors.horizontalCenter: sample.horizontalCenter
                    anchors.top: spacer.bottom
                    text:
                        if(0!=(Math.round(min+(index)*(max-min)/(numNotches()-1))-(min+(index)*(max-min)/(numNotches()-1))))
                        {(min+(index)*(max-min)/(numNotches()-1)).toFixed(decimalsMaj)}
                        else
                        {(min+(index)*(max-min)/(numNotches()-1)).toFixed(0)}
                    font.family: fontMajFamily
                    color: asse.fontMajColor
                    font.pointSize: fontMajSize
                }

            }


        }


    }

}
