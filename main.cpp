#include <QtGui/QGuiApplication>
#include "qtquick2applicationviewer.h"
#include "Oscilloscope.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    qmlRegisterType<Oscilloscope>("QuickRealTimeGraph", 1, 0, "OscilloscopePlotter");

    QtQuick2ApplicationViewer viewer;
    viewer.setMainQmlFile(QStringLiteral("qml/QmlPlotter2/main.qml"));
    viewer.showExpanded();

    return app.exec();
}
