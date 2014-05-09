import QtQuick 2.2
import QuickRealTimeGraph  1.0

Rectangle {
    id:axis

    property int    major:          3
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

    function numNotches() { return axis.major+axis.minor*(axis.major-1)}
    function axesEffectiveWidth(){return axis.width-leftMargin-rightMargin}

    AxisSettings{
        id: axisLabels
        max:axis.max
        min: axis.min
        gridNumLines: axis.major
        subGridNumLines: axis.minor
    }

    Row{
        id:rowGrid
        x: leftMargin - ( axesEffectiveWidth()/(major-1)/2)
        Repeater{
            id: gridRepeater
            model: axisLabels.gridLables
            Rectangle
            {
                id: rGrid
                color:"transparent"
                width: axesEffectiveWidth()/(major-1)
                height:axis.height
                Rectangle{
                    id:gridSpacer
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.top:parent.top
                    height:textMajDist
                    width: parent.width
                    color:"transparent"
                }
                Text{
                    id:gridLabel
                    anchors.horizontalCenter: rGrid.horizontalCenter
                    anchors.top:gridSpacer.bottom
                    font.family: fontMajFamily
                    color: fontMajColor
                    font.pointSize: fontMajSize
                    opacity: opacityMaj
                    visible: textMajVisible
                    text: modelData
                }
            }
        }
    }

    Row{
        id:rowSubGrid
        x: leftMargin - axesEffectiveWidth()/((numNotches()-1)*2)
        Repeater{   //--- SUB GRID ----
            id: subGridRepeater
            model: axisLabels.subGridLables//numNotches()
            Rectangle
            {
                id: rSubGrid
                color:"transparent"
                width: axesEffectiveWidth()/(numNotches()-1)
                height:axis.height
                Rectangle{
                    id:subGridSpacer
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.top:parent.top
                    height:textMinDist
                    width: parent.width
                    color:"transparent"
                }
                Text{
                    id:subGridLabel
                    anchors.horizontalCenter: rSubGrid.horizontalCenter
                    anchors.top:subGridSpacer.bottom
                    font.family: fontMinFamily
                    color: fontMinColor
                    font.pointSize: fontMinSize
                    opacity: opacityMin
                    visible: textMinVisible
                    text: modelData//axisLabels.getSubGridLabel(index)
                }
            }
        }

    }

}
    /*
    Row{
        id:row
        anchors.horizontalCenter: parent.horizontalCenter
        Repeater{
            model:numNotches()
            Rectangle{
                id:sample
                color:"transparent"
                width: axesEffectiveWidth()/(numNotches()-1) - 0.5
                height: axis.height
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
                    color: axis.fontMajColor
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
*/
