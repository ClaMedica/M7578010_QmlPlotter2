import QtQuick 2.0

ListModel {

    property string popUp: "Track x"
    property string family: "none"
    property string name:"none"
    property string type: "none"
    property int pointer:0 //numero del frame
    property string color:"none"
    property real code:0//codice della traccia
    property var strList:["popUp","family","name","type","pointer","color","code"]

    function setProperty(role,value)
    {
        //console.log("propChange",role,value)
        switch(role)
        {
        case "popUp":popUp=value;break;
        case "family":family=value;break;
        case "name":name=value;break;
        case "type":type=value;break;
        case "pointer":pointer=value;break;
        case "color":color=value;break;
        case "code":code=value;break;
        default:console.log("TrackModel: Should not be Here!!!",role,value);break;
        }

    }

}
