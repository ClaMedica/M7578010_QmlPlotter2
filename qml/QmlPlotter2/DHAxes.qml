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
    Row{
        id:row
        anchors.horizontalCenter: asse.horizontalCenter
        Repeater{
            model:num_labels
            Rectangle{
                id:sample
                color:"transparent"
                width: (asse.width-rightMargin-leftMargin)/(num_labels-1)-1
                height:asse.height
                Rectangle{
                    id:tacca
                    anchors.horizontalCenter: sample.horizontalCenter
                    anchors.top:sample.top
                    height:notchLength
                    width:notchThikness
                    color:notchColor
                }
                Rectangle{
                    id:spacer
                    anchors.horizontalCenter: sample.horizontalCenter
                    anchors.top:tacca.bottom
                    height:textDist
                    width:notchThikness
                    color:"transparent"
                }
                Text{
                    id:testo
                    anchors.horizontalCenter: sample.horizontalCenter
                    anchors.top: spacer.bottom
                    text:
                        if(0!=(Math.round(min+(index)*(max-min)/(num_labels-1))-(min+(index)*(max-min)/(num_labels-1))))
                        {(min+(index)*(max-min)/(num_labels-1)).toFixed(decimals)}
                        else
                        {(min+(index)*(max-min)/(num_labels-1)).toFixed(0)}
                    font.family: fontFamily
                    color: asse.fontColor
                    font.pointSize: fontSize
                }

            }


        }


    }

}
