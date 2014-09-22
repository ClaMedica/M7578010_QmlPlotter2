import QtQuick 2.0

ListModel {

    property string popUp: "Marker x"
    property real val:0
    property int number:0 //numero del marker
    property int lock:0
    property string color:"red"
    property string type:"An"
    property int visible:1
    property var strList:["popUp","val","number","lock","type","visible"]

    function setProperty(role,value)
    {
        //console.log("propChange",role,value)
        switch(role)
        {
        case "popUp":popUp=value;break;
        case "val":val=value;break;
        case "number":number=value;break;
        case "lock":lock=value;break;
        case "type":
            type=value;
            switch(type)
            {
            case "Alarm":color="red";break;
            case "Time":color="green";break;
            case "Warning":color="yellow";break;
            default:console.log("MarkerModel: Should not be Here!!!",role,value);break;
            }
            break;
        case "visible":visible=value;break;
        default:console.log("MarkerModel: Should not be Here!!!",role,value);break;
        }

    }

}
