#include <QtGui/QGuiApplication>
#include "qtquick2applicationviewer.h"
#include "Plot2D.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    qmlRegisterType<Plot2D>("QuickRealTimeGraph", 1, 0, "Plot2D");
    qmlRegisterType<PlotGrid2D>("QuickRealTimeGraph", 1, 0, "PlotGrid2D");
    qmlRegisterType<PlotSubGrid2D>("QuickRealTimeGraph", 1, 0, "PlotSubGrid2D");

    QtQuick2ApplicationViewer viewer;
    viewer.setMainQmlFile(QStringLiteral("qml/QmlPlotter2/main.qml"));
    viewer.showExpanded();

    return app.exec();
}
