import QtQuick 2.2


Rectangle {
    id:asse
    property int    mayor:          3
    property int    minor:          3
    property int    decimals:       1
    property real   max:            10
    property real   min:            0
    //Proprietà del testo Major
    property string fontMajFamily:     "ubuntu"
    property color  fontMajColor:      "white"
    property int    fontMajSize:       12
    property int    textMajDist:       10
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
    function axesEffectiveHeight(){return asse.height-topMargin-bottomMargin}
    Column{
        id:col
        y: topMargin -( axesEffectiveHeight()/(numNotches()*2))
        Repeater{
            model:numNotches()
            Rectangle{
                id:sample
                color:"transparent"
                height: axesEffectiveHeight()/(numNotches()-1) - 0.5 //0.5 for rounding
                width:asse.width              
                Rectangle{
                    id:spacer
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.right:parent.right
                    width:textMajDist
                    height: parent.height
                    color:"transparent"
                }
                Text{
                    id:testo
                    anchors.verticalCenter: sample.verticalCenter
                    anchors.right:spacer.left
                    font.family: fontMajFamily
                    color: asse.fontMajColor
                    font.pointSize: fontMajSize
                    opacity: opacityMaj
                    visible: textMajVisible
                    text:
                        if(0!=(Math.round(min+(numNotches()-1-index)*(max-min)/(numNotches()-1))-(min+(numNotches()-1-index)*(max-min)/(numNotches()-1))))
                        {(min+(numNotches()-1-index)*(max-min)/(numNotches()-1)).toFixed(decimals)}
                        else
                        {(min+(numNotches()-1-index)*(max-min)/(numNotches()-1)).toFixed(0)}

                }

            }
        }
    }



}
