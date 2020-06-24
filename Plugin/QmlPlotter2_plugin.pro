TEMPLATE = lib
TARGET = QmlPlotter

VERSION = 1.1.0
CONFIG += skip_target_version_ext

QT += qml quick widgets
CONFIG += qt plugin
DEFINES += QT_MESSAGELOGCONTEXT

TARGET = $$qtLibraryTarget($$TARGET)
uri = MPlotModule

INCLUDEPATH +=  Libcpp \
                ../../M8078027_MGlobal \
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
    ../Source/Plot/Tools/polygonitem.cpp \
    ../Source/Libcpp/configmanager.cpp \
    ../../M8078027_MGlobal/msignal.cpp \
    ../../M8078027_MGlobal/ancestry.cpp \
    ../../M8078027_MGlobal/global.cpp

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
    ../Source/Plot/Tools/polygonitem.h \
    ../Source/Libcpp/configmanager.h \
    ../../M8078027_MGlobal/msignal.h \
    ../../M8078027_MGlobal/ancestry.h \
    ../../M8078027_MGlobal/global.h

OTHER_FILES = ../Source/QML/MPlot2DRealTime.qml \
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
    ../Source/QML/Tools/MLegend.qml \
    ../Source/QML/Tools/MMarkerStack.qml

LINUXDESKTOP {
#percorso macchina virtuale relab
#rootPath = /home/user/prj/medica/Software
#percorso con cartella condivisa IMX6
#rootPath = /mnt/hgfs/Piattaforma70
#path giorgio
rootPath = /sviluppo/qt/Piattaforma70

    #creo la cartella da copiare in giro
    plugin.path = $${rootPath}\Build-Linux\CommonPlugin\MPlotModule
    plugin.files += $${rootPath}\Build-Linux\QmlPlotter\libQmlPlotter.so
    plugin.files += $${rootPath}\QmlPlotter2\Source\QML\*.*
    plugin.files += $${rootPath}\QmlPlotter2\Source\QML\Models
    plugin.files += $${rootPath}\QmlPlotter2\Source\QML\Tools
    plugin.files += $${rootPath}\QmlPlotter2\Plugin\qmldir
    INSTALLS += plugin

DEFINES += nullptr=NULL
}

PICOFLOW {
QMAKE_CXXFLAGS += -Wno-psabi

#percorso macchina virtuale relab
#rootPath = /home/user/prj/medica/Software
#percorso con cartella condivisa IMX6
rootPath = /sviluppo/qt/Piattaforma70

    #creo la cartella da copiare in giro
    plugin.path = $${rootPath}\Build-IMX6\CommonPlugin\MPlotModule
    plugin.files += $${rootPath}\Build-IMX6\QmlPlotter\libQmlPlotter.so
    plugin.files += $${rootPath}\QmlPlotter2\Source\QML\*.*
    plugin.files += $${rootPath}\QmlPlotter2\Source\QML\Models
    plugin.files += $${rootPath}\QmlPlotter2\Source\QML\Tools
    plugin.files += $${rootPath}\QmlPlotter2\Plugin\qmldir
    INSTALLS += plugin
#    pluginA.path = $${rootPath}\AcqTool\Modules\PicoFlow\MPlotModule
#    pluginA.files += $${rootPath}\Build-IMX6\QmlPlotter\libQmlPlotter.so
#    pluginA.files += $${rootPath}\QmlPlotter2\Source\QML\*.*
#    pluginA.files += $${rootPath}\QmlPlotter2\Source\QML\Models
#    pluginA.files += $${rootPath}\QmlPlotter2\Source\QML\Tools
#    pluginA.files += $${rootPath}\QmlPlotter2\Plugin\qmldir
#    INSTALLS += pluginA

DEFINES += nullptr=NULL
}

android {
    !equals(_PRO_FILE_PWD_, $$OUT_PWD) {
    #creo la cartella da copiare in giro
        plugin.path   = $${rootPath}\Build\Emulator\MPlotModule
        plugin.files += $${rootPath}\QmlPlotter2\Source\QML\*.*
        plugin.files += $${rootPath}\QmlPlotter2\Source\QML\Models
        plugin.files += $${rootPath}\QmlPlotter2\Source\QML\Tools
        plugin.files += $${rootPath}\QmlPlotter2\Plugin\qmldir
        INSTALLS += plugin
    }
}

win32 {
#percorso tecnoideal
#rootPath = D:\Software\Piattaforma70
#percorso acer luca
#rootPath = C:\Users\Mez\Lavoro\Software
#percorso Claudia
rootPath = E:\Piattaforma70

    #creo la cartella da copiare in giro
    plugin.path = $${rootPath}\Build\CommonPlugin\MPlotModule
    plugin.files += $$shell_path($$OUT_PWD)\release\QmlPlotter.dll
    plugin.files += $${rootPath}\QmlPlotter2\Source\QML\*.*
    plugin.files += $${rootPath}\QmlPlotter2\Source\QML\Models
    plugin.files += $${rootPath}\QmlPlotter2\Source\QML\Tools
    plugin.files += $${rootPath}\QmlPlotter2\Plugin\qmldir
    INSTALLS += plugin
    pluginA.path = $${rootPath}\AcqTool\Resources\MPlotModule
    pluginA.files += $$shell_path($$OUT_PWD)\release\QmlPlotter.dll
    pluginA.files += $${rootPath}\QmlPlotter2\Source\QML\*.*
    pluginA.files += $${rootPath}\QmlPlotter2\Source\QML\Models
    pluginA.files += $${rootPath}\QmlPlotter2\Source\QML\Tools
    pluginA.files += $${rootPath}\QmlPlotter2\Plugin\qmldir
    INSTALLS += pluginA
}

DISTFILES += \
    qmldir


TRANSLATIONS += QmlPlotter.xlf \
                QmlPlotter_it.xlf \
                QmlPlotter_no.xlf \
                QmlPlotter_fr.xlf \
                QmlPlotter_pl.xlf

lupdate_only{
    SOURCES += ../Source/QML/*.qml \
               ../Source/QML/Tools/*.qml \
               ../Source/QML/Models/*.qml
}












