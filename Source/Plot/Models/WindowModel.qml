import QtQuick 2.0

ListModel {

    property string popUp: "Window x"
    property real xMin:0
    property real xMax:1
    property real yMin:0
    property real yMax:1
    property int number:0 //numero del marker
    property string color:"red"
    property var strList:["popUp","xMin","xMax","yMin","yMax","number","color"]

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
        case "number":visible=value;break;
        case "color":color=value;break;
        default:console.log("WindowModel: Should not be Here!!!",role,value);break;
        }

    }

}
