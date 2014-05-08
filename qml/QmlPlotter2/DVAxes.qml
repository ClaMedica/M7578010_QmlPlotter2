import QtQuick 2.2


Rectangle {
    id:asse
    property int    mayor:          3
    property int    minor:          3
    property int    decimals:       1
    property real   max:            10
    property real   min:            0
    //Proprietà del testo
    property string fontFamily:     "ubuntu"
    property color  fontColor:      "white"
    property int    fontSize:       12
    //Proprietà della tacchetta
    property int    notchThikness:  3           //spessore della tacca
    property color  notchColor:     "white"     //colore tacca
    property int    notchLength:    10
    property int    textDist:       10
    //Proprietà dell'oggetto
    color:"transparent"

    function numNotches() { return asse.mayor+asse.minor*(asse.mayor-1)}
    function axesEffectiveHeight(){return asse.height-topMargin-bottomMargin}
    Column{
        id:col
        y: topMargin -( axesEffectiveHeight()/(numNotches()*2)) + notchThikness
        Repeater{
            model:numNotches()
            Rectangle{
                id:sample
                color:"transparent"
                height: axesEffectiveHeight()/(numNotches()-1) - 0.5 //0.5 for rounding
                width:asse.width              
                Rectangle{
                    id:tacca
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.right:parent.right
                    width:notchLength
                    height:notchThikness
                    color:"transparent"//notchColor
                }
                Rectangle{
                    id:spacer
                    anchors.verticalCenter: sample.verticalCenter
                    anchors.right:tacca.left
                    width:textDist
                    height:notchThikness
                    color:"transparent"
                }
                Text{
                    id:testo
                    anchors.verticalCenter: sample.verticalCenter
                    anchors.right:spacer.left
                    text:
                        if(0!=(Math.round(min+(numNotches()-1-index)*(max-min)/(numNotches()-1))-(min+(numNotches()-1-index)*(max-min)/(numNotches()-1))))
                        {(min+(numNotches()-1-index)*(max-min)/(numNotches()-1)).toFixed(decimals)}
                        else
                        {(min+(numNotches()-1-index)*(max-min)/(numNotches()-1)).toFixed(0)}
                    font.family: fontFamily
                    color: asse.fontColor
                    font.pointSize: fontSize
                }

            }
        }
    }



}
