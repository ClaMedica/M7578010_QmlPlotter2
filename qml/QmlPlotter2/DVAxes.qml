import QtQuick 2.2


Rectangle {
    id:asse
    property int    mayor:          3
    property int    minor:          3
    property int    num_labels:     mayor+minor*(mayor-1)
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

    Column{
        id:col
        anchors.verticalCenter: asse.verticalCenter
        Repeater{
            model:num_labels
            Rectangle{
                id:sample
                color:"transparent"
                height: (asse.height-topMargin-bottomMargin)/(num_labels-1)-1
                width:asse.width
                Rectangle{
                    id:tacca
                    anchors.verticalCenter: sample.verticalCenter
                    anchors.right:sample.right
                    width:notchLength
                    height:notchThikness
                    color:notchColor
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
                        if(0!=(Math.round(min+(num_labels-1-index)*(max-min)/(num_labels-1))-(min+(num_labels-1-index)*(max-min)/(num_labels-1))))
                        {(min+(num_labels-1-index)*(max-min)/(num_labels-1)).toFixed(decimals)}
                        else
                        {(min+(num_labels-1-index)*(max-min)/(num_labels-1)).toFixed(0)}
                    font.family: fontFamily
                    color: asse.fontColor
                    font.pointSize: fontSize
                }

            }


        }
    }



}
