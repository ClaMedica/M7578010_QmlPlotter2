TEMPLATE = lib
TARGET = QmlPlotter
QT += qml quick widgets
CONFIG += qt plugin
DEFINES += QT_MESSAGELOGCONTEXT

TARGET = $$qtLibraryTarget($$TARGET)
uri = MPlotModule

INCLUDEPATH +=  Libcpp \
                ../../MGlobal \                
                ../Source/Libcpp \
                ../Source/Plot \
                ../Source/Plot/Tools \
                ../Source/QML \
                ../Source/QML/Models \
                ../Source/QML/Tools

# Input
SOURCES += \
    qmlplotter_plugin.cpp \
    ../Source/Libcpp/SampledSignals.cpp \
    ../Source/Libcpp/SimpleTCPChannel.cpp \
    ../Source/Libcpp/SimpleTCPClient.cpp \
    ../Source/Plot/AxisSettings.cpp \
    ../Source/Plot/Plot2D.cpp \
    ../Source/Plot/Plot2DTCPClient.cpp \
    ../Source/Plot/PlotGeometries.cpp \
    ../Source/Plot/PlotTransforms.cpp \
    ../Source/Plot/Tools/dcursor.cpp \
    ../../MGlobal/msignal.cpp \
    ../Source/Libcpp/configmanager.cpp \
    ../../MGlobal/ancestry.cpp \
    ../../MGlobal/global.cpp


HEADERS += \
    qmlplotter_plugin.h \
    ../Source/Libcpp/SampledSignals.h \
    ../Source/Libcpp/SimpleTCPChannel.h \
    ../Source/Libcpp/SimpleTCPClient.h \
    ../Source/Libcpp/Vect.h \
    ../Source/Plot/AxisSettings.h \
    ../Source/Plot/Plot2D.h \
    ../Source/Plot/Plot2DTCPClient.h \
    ../Source/Plot/PlotGeometries.h \
    ../Source/Plot/PlotTransforms.h \
    ../Source/Plot/Tools/dcursor.h \
    ../../MGlobal/msignal.h \
    ../Source/Libcpp/configmanager.h \
    ../../MGlobal/ancestry.h \
    ../../MGlobal/global.h


OTHER_FILES = qmldir \
    ../Source/QML/MPlot2DRealTime.qml \
    ../Source/QML/Tools/DHAxes.qml \
    ../Source/QML/Tools/DVAxes.qml \
    ../Source/QML/Tools/MCursor.qml \
    ../Source/QML/MPlot2D.qml \
    ../Source/QML/Tools/MXYCursor.qml \
    ../Source/QML/Tools/MCursorX.qml \
    ../Source/QML/Tools/MCursorY.qml \
    ../Source/QML/Tools/MZoomer.qml \
    ../Source/QML/Tools/MMarker.qml \
    ../Source/QML/Models/MarkerModel.qml\
    ../Source/QML/Models/PlotModel.qml\
    ../Source/QML/MPlot2DStack.qml \
    ../Source/QML/MPlot2DRealStack.qml \
    ../Source/QML/Tools/MFrameStack.qml \
    ../Source/QML/Models/FrameModel.qml \
    ../Source/QML/Tools/MFrame.qml \
    ../Source/QML/Tools/MColorMap.qml \
    ../Source/QML/Tools/MColorStrip.qml\
    ../Source/QML/Models/TrackModel.qml\
    ../Source/QML/Models/ParameterModel.qml \
    ../Source/QML/Tools/MLegend.qml

win{
!equals(_PRO_FILE_PWD_, $$OUT_PWD) {
    copy_qmldir.target = $$OUT_PWD/qmldir
    copy_qmldir.depends = $$_PRO_FILE_PWD_/qmldir
    copy_qmldir.commands = $(COPY_FILE) \"$$replace(copy_qmldir.depends, /, $$QMAKE_DIR_SEP)\" \"$$replace(copy_qmldir.target, /, $$QMAKE_DIR_SEP)\"
    QMAKE_EXTRA_TARGETS += copy_qmldir
    PRE_TARGETDEPS += $$copy_qmldir.target
}
}
android{
!equals(_PRO_FILE_PWD_, $$OUT_PWD) {
    copy_qmldir.target = $$OUT_PWD/qmldir
    copy_qmldir.depends = $$_PRO_FILE_PWD_/qmldir
    copy_qmldir.commands = $(COPY_FILE) \"$$replace(copy_qmldir.depends, /, $$QMAKE_DIR_SEP)\" \"$$replace(copy_qmldir.target, /, $$QMAKE_DIR_SEP)\"
    QMAKE_EXTRA_TARGETS += copy_qmldir
    #PRE_TARGETDEPS += $$copy_qmldir.target
}
}
qmldir.files = qmldir
unix {
    installPath = $$[QT_INSTALL_QML]/$$replace(uri, \\., /)
    qmldir.path = $$installPath
    target.path = $$installPath
    INSTALLS += target qmldir
}

DISTFILES += \
    ../Source/QML/Tools/MMarkerStack.qml

