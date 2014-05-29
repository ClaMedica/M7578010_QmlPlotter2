#include <QtGui/QGuiApplication>
#include "qtquick2applicationviewer.h"
#include "Plot2D.h"
#include "Vect.h"
#include "AxisSettings.h"
#include "WaveFormTest.h"
#include "Tools/dcursor.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    qRegisterMetaType<FloatVect>();
    qRegisterMetaType<DoubleVect>();
    qRegisterMetaType<PointFVect>();

    //qmlRegisterType<MTrack>("MPlotModule", 1, 0, "MTrack");
    qmlRegisterType<DCursor>("MPlotModule", 1, 0, "DCursor");
    qmlRegisterType<PointFVect>("QmlPlotter", 1, 0, "PointFVect");
    qmlRegisterType<DoubleVect>("QmlPlotter", 1, 0, "DoubleVect");
    qmlRegisterType<DoubleVect>("QmlPlotter", 1, 0, "FloatVect");
    qmlRegisterType<Plot2DRealTime>("MPlotModule", 1, 0, "Plot2DRealTime");
    qmlRegisterType<PlotGrid2D>("MPlotModule", 1, 0, "PlotGrid2D");
    qmlRegisterType<AxisSettings>("MPlotModule", 1, 0, "AxisSettings");
    qmlRegisterType<Plot2DStationary>("MPlotModule", 1, 0, "Plot2DStationary");
    qmlRegisterType<WaveFormTest>("MPlotModule", 1, 0, "WaveFormTest");

    QtQuick2ApplicationViewer viewer;
    //viewer.addImportPath("/media/DATA/QtProjects/QtMenfis/QmlPlotter2/Source/QML");
    //viewer.addImportPath("/home/luca/Lavoro/Progetto Doppler/QmlPlotter2");
    viewer.setMainQmlFile(QStringLiteral("qml/Test/main.qml"));
    viewer.showExpanded();

    return app.exec();
}
