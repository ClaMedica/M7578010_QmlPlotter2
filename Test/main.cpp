#include <QtGui/QGuiApplication>
#include "qtquick2applicationviewer.h"
#include "Plot2D.h"
#include "Vect.h"
#include "AxisSettings.h"
#include "WaveFormTest.h"
#include "dcursor.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    qRegisterMetaType<FloatVect>();
    qRegisterMetaType<DoubleVect>();
    qRegisterMetaType<PointFVect>();

    qmlRegisterType<DCursor>("MPlotModule", 1, 0, "DCursor");
    qmlRegisterType<PointFVect>("MPlotModule", 1, 0, "PointFVect");
    qmlRegisterType<DoubleVect>("MPlotModule", 1, 0, "DoubleVect");
    qmlRegisterType<DoubleVect>("MPlotModule", 1, 0, "FloatVect");
    qmlRegisterType<Plot2DRealTime>("MPlotModule", 1, 0, "Plot2DRealTime");
    qmlRegisterType<PlotGrid2D>("MPlotModule", 1, 0, "PlotGrid2D");
    qmlRegisterType<AxisSettings>("MPlotModule", 1, 0, "AxisSettings");
    qmlRegisterType<WaveFormTest>("MPlotModule", 1, 0, "WaveFormTest");

    QtQuick2ApplicationViewer viewer;
    //viewer.addImportPath("/home/luca/Lavoro/ProveQML/UsefulOBJ");
    //viewer.addImportPath("/home/luca/Lavoro/ProgettoDoppler");

    viewer.setMainQmlFile(QStringLiteral("../Test/qml/main.qml"));
    viewer.showExpanded();

    return app.exec();
}
