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
    property int    textMajDist:       0
    property bool   textMajVisible:    true
    property real   opacityMaj:        1.0
    //Proprietà del testo Minor
    property string fontMinFamily:     "ubuntu"
    property color  fontMinColor:      "white"
    property int    fontMinSize:       12
    property int    textMinDist:       10
    property bool   textMinVisible:    true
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
                width: axesEffectiveWidth()/(numNotches()-1) - 0.5
                height: asse.height
                Rectangle{
                    id:spacer
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.top:parent.top
                    height:textMajDist
                    color:"transparent"
                }
                Text{
                    id:testo
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.top: spacer.bottom
                    font.family: fontMajFamily
                    color: asse.fontMajColor
                    font.pointSize: fontMajSize
                    opacity: opacityMaj
                    visible: textMajVisible
                    text:
                        if(0!=(Math.round(min+(index)*(max-min)/(numNotches()-1))-(min+(index)*(max-min)/(numNotches()-1))))
                        {(min+(index)*(max-min)/(numNotches()-1)).toFixed(decimalsMaj)}
                        else
                        {(min+(index)*(max-min)/(numNotches()-1)).toFixed(0)}

                }
            }
        }
    }

}
