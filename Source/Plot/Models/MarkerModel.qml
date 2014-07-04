import QtQuick 2.0

ListModel {

    property string mex: "Marker x"
    property real def:0
    property int num:0
    property bool blo:false
    property string col:"red"
    property bool vis:true

    property var strList:["mex","def","num","blo","col","vis"]
	

    property int roleCount:strList.length()
    function setProperty(role,value)
    {
        switch(role)
        {
        case "mex":mex=value;break;
        case "def":def=value;break;
        case "num":num=value;break;
        case "blo":blo=value;break;
        case "col":col=value;break;
        case "vis":vis=value;break;
        default:console.log("Should not be Here!!!");break;
        }

    }

}
