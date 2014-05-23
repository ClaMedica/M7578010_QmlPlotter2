#include "qmlplotter_plugin.h"
#include "myitem.h"
#include "Plot/Plot2D.h"
#include "Libcpp/Vect.h"
#include "Plot/AxisSettings.h"
#include "Plot/Tools/dcursor.h"
#include <qqml.h>

void QmlPlotterPlugin::registerTypes(const char *uri)
{
    // @uri MPlotModule

    qmlRegisterType<MTrack>(uri, 1, 0, "MTrack");
    qmlRegisterType<DCursor>(uri, 1, 0, "DCursor");
    qmlRegisterType<PointFVect>(uri, 1, 0, "PointFVect");
    qmlRegisterType<DoubleVect>(uri, 1, 0, "DoubleVect");
    qmlRegisterType<DoubleVect>(uri, 1, 0, "FloatVect");
    qmlRegisterType<Plot2DRealTime>(uri, 1, 0, "Plot2DRealTime");
    qmlRegisterType<PlotGrid2D>(uri, 1, 0, "PlotGrid2D");
    qmlRegisterType<Plot2DAbstarct>(uri, 1, 0, "Plot2DAbstract");
    qmlRegisterType<AxisSettings>(uri, 1, 0, "AxisSettings");
    qmlRegisterType<Plot2DStationary>(uri, 1, 0, "Plot2DStationary");

}


