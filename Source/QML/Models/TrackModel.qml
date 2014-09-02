import QtQuick 2.0

ListModel {

    property string popUp: "Track x"
    property int pointer:0 //numero del frame
    property string color:"red"
    property var strList:["popUp","pointer","color"]

    function setProperty(role,value)
    {
        //console.log("propChange",role,value)
        switch(role)
        {
        case "popUp":popUp=value;break;
        case "pointer":pointer=value;break;
        case "color":color=value;break;
        default:console.log("TrackModel: Should not be Here!!!",role,value);break;
        }

    }

}
