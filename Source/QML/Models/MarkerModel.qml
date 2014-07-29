import QtQuick 2.0

ListModel {

    property string popUp: "Marker x"
    property real defaultValue:0
    property int number:0 //numero del marker
    property int lock:0
    property string color:"red"
    property int visible:0
    property var strList:["popUp","defaultValue","number","lock","color","visible"]

    function setProperty(role,value)
    {
        //console.log("propChange",role,value)
        switch(role)
        {
        case "popUp":popUp=value;break;
        case "defaultValue":defaultValue=value;break;
        case "number":number=value;break;
        case "lock":lock=value;break;
        case "color":color=value;break;
        case "visible":visible=value;break;
        default:console.log("MarkerModel: Should not be Here!!!",role,value);break;
        }

    }

}
