import QtQuick 2.0

ListModel {
    property string popUp: "Marker x"
    property string family: "none"
    property string name: "none"
    property string type: "none"
    property real val:0
    property real code:0 //codice del marker
    property int lock:0
    property string color:"red"
    property string key:"An"
    property int visible:1
    property var strList:["popUp","family","name","type","val","code","lock","key","visible"]

    onKeyChanged:
    {
        switch(key)
        {
        case "Op":color="red";break;
        case "Time":color="green";break;
        case "An":color="yellow";break;
        case "Custom":color="white";break;
        default:color="transparent";break;
        }
    }

    function setProperty(role,value)
    {
        //console.log("propChange",role,value)
        switch(role)
        {
        case "popUp":popUp=value;break;
        case "family":family=value;break;
        case "name":name=value;break;
        case "type":type=value;break;
        case "val":val=value;break;
        case "code":code=value;break;
        case "lock":lock=value;break;
        case "key":key=value;break;
        case "visible":visible=value;break;
        default:console.log("MarkerModel: Should not be Here!!!",role,value);break;
        }

    }

}
