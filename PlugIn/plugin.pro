TEMPLATE = lib
TARGET = plugin
QT += qml quick
CONFIG += qt plugin

TARGET = $$qtLibraryTarget($$TARGET)
uri = MPlotModule

# Input
SOURCES += \
    plugin_plugin.cpp \
    ../Source/CPP/Libcpp/SampledSignals.cpp \
    ../Source/CPP/Libcpp/SimpleTCPChannel.cpp \
    ../Source/CPP/Libcpp/SimpleTCPClient.cpp \
    ../Source/CPP/Plot/AxisSettings.cpp \
    ../Source/CPP/Plot/Plot2D.cpp \
    ../Source/CPP/Plot/Plot2DTCPClient.cpp \
    ../Source/CPP/Plot/PlotGeometries.cpp \
    ../Source/CPP/Plot/PlotTransforms.cpp \
    ../Source/CPP/Plot/Tools/dcursor.cpp

HEADERS += \
    plugin_plugin.h \
    ../Source/CPP/Libcpp/SampledSignals.h \
    ../Source/CPP/Libcpp/SimpleTCPChannel.h \
    ../Source/CPP/Libcpp/SimpleTCPClient.h \
    ../Source/CPP/Libcpp/Vect.h \
    ../Source/CPP/Plot/AxisSettings.h \
    ../Source/CPP/Plot/Plot2D.h \
    ../Source/CPP/Plot/Plot2DTCPClient.h \
    ../Source/CPP/Plot/PlotGeometries.h \
    ../Source/CPP/Plot/PlotTransforms.h \
    ../Source/CPP/Plot/Tools/dcursor.h

OTHER_FILES = qmldir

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

INCLUDEPATH += ../Source/CPP/Libcpp \
               ../Source/CPP/Plot \
               ../Source/CPP/Plot/Tools
