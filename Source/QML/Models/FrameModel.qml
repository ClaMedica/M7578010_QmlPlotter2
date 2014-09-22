import QtQuick 2.0

ListModel {

    property string popUp: "Frame x"
    property real xMin:0
    property real xMax:1
    property real yMin:0
    property real yMax:1
    property int resizeable:0
    property int number:0 //numero del frame
    property string color:"red"
    property var strList:["popUp","xMin","xMax","yMin","yMax","number","color","resizeable"]

    function setProperty(role,value)
    {
        //console.log("propChange",role,value)
        switch(role)
        {
        case "popUp":popUp=value;break;
        case "xMin":xMin=value;break;
        case "xMax":xMax=value;break;
        case "yMin":yMin=value;break;
        case "yMax":yMax=value;break;
        case "number":number=value;break;
        case "color":color=value;break;
        case "resizeable":resizeable=value;break;
        default:console.log("WindowModel: Should not be Here!!!",role,value);break;
        }

    }

}
