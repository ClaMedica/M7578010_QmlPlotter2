TEMPLATE = lib
TARGET = QmlPlotter
QT += qml quick
CONFIG += qt plugin

TARGET = $$qtLibraryTarget($$TARGET)
uri = MPlotModule

# Input
SOURCES += \
    qmlplotter_plugin.cpp \
    Libcpp/SampledSignals.cpp \
    Libcpp/SimpleTCPChannel.cpp \
    Libcpp/SimpleTCPClient.cpp \
    Plot/Tools/dcursor.cpp \
    Plot/AxisSettings.cpp \
    Plot/Plot2D.cpp \
    Plot/Plot2DTCPClient.cpp \
    Plot/PlotGeometries.cpp \
    Plot/PlotTransforms.cpp \
    ../../MGlobal/mtrack.cpp

HEADERS += \
    qmlplotter_plugin.h \
    Libcpp/SampledSignals.h \
    Libcpp/SimpleTCPChannel.h \
    Libcpp/SimpleTCPClient.h \
    Libcpp/Vect.h \
    Plot/Tools/dcursor.h \
    Plot/AxisSettings.h \
    Plot/Plot2D.h \
    Plot/Plot2DTCPClient.h \
    Plot/PlotGeometries.h \
    Plot/PlotTransforms.h \
    ../../MGlobal/global.h \
    ../../MGlobal/mtrack.h

OTHER_FILES = qmldir \
    qml/QmlPlotter2/Tools/DHAxes.qml \
    qml/QmlPlotter2/Tools/DVAxes.qml \
    qml/QmlPlotter2/Tools/MCursor.qml \
    qml/QmlPlotter2/QmlPlot2DRealTime.qml \
    qml/QmlPlotter2/MPlot2D.qml

!equals(_PRO_FILE_PWD_, $$OUT_PWD) {
    copy_qmldir.target = $$OUT_PWD/qmldir
    copy_qmldir.depends = $$_PRO_FILE_PWD_/qmldir
    copy_qmldir.commands = $(COPY_FILE) \"$$replace(copy_qmldir.depends, /, $$QMAKE_DIR_SEP)\" \"$$replace(copy_qmldir.target, /, $$QMAKE_DIR_SEP)\"
    QMAKE_EXTRA_TARGETS += copy_qmldir
    PRE_TARGETDEPS += $$copy_qmldir.target
}

qmldir.files = qmldir
unix {
    installPath = $$[QT_INSTALL_QML]/$$replace(uri, \\., /)
    qmldir.path = $$installPath
    target.path = $$installPath
    INSTALLS += target qmldir
}

