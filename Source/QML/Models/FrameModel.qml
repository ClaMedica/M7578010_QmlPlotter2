import QtQuick 2.0

ListModel {

    property string popUp: "Frame x"
    property string family: "none"
    property string name:"none"
    property string type: "none"
    property var enCh:[]
    property real xMin:0
    property real xMax:1
    property real yMin:0
    property real yMax:1
    property int resizeable:0
    property real code:0 //numero del frame
    property string color:"red"
    property var strList:["popUp","family","name","type","enCh","xMin","xMax","yMin","yMax","code","color","resizeable"]

    function setProperty(role,value)
    {
        //console.log("propChange",role,value)
        switch(role)
        {
        case "popUp":popUp=value;break;
        case "family":family=value;break;
        case "name":name=value;break;
        case "type":type=value;break;
        case "enCh":enCh=value;break;
        case "xMin":xMin=value;break;
        case "xMax":xMax=value;break;
        case "yMin":yMin=value;break;
        case "yMax":yMax=value;break;
        case "code":code=value;break;
        case "color":color=value;break;
        case "resizeable":resizeable=value;break;
        default:console.log("WindowModel: Should not be Here!!!",role,value);break;
        }

    }

}
