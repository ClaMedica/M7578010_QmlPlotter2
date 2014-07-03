import QtQuick 2.0

ListModel {

    property string mex: "Marker x"
    property real def:0
    property int num:0
    property bool blo:false
    property string col:"red"

    property int roleCount:5
    function setProperty(role,value)
    {
        switch(role)
        {
        case 0:mex=value;break;
        case 1:def=value;break;
        case 2:num=value;break;
        case 3:blo=value;break;
        case 4:col=value;break;
        default:console.log("Should not be Here!!!");break;
        }

    }

}
