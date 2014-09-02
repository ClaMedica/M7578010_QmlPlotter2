import QtQuick 2.0
ListModel {

    property string name: "Par 0"
    property real min:0
    property real max:100    
    property real val:0
    property real stepSize:0.1
    property var strList:["name","min","max","val","stepSize"]

    function setProperty(role,value)
    {
        //console.log("propChange",role,value)
        switch(role)
        {
        case "name":name=value;break;
        case "max":max=value;break;
        case "min":min=value;break;
        case "val":val=value;break;
        case "stepSize":stepSize=value;break;
        default:console.log("ParameterModel: Should not be Here!!!",role,value);break;
        }

    }

}
