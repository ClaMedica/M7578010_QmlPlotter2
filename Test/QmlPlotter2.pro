# Add more folders to ship with the application, here
folder_01.source = qml
folder_01.target = qml
DEPLOYMENTFOLDERS = folder_01

# Additional import path used to resolve QML modules in Creator's code model
QML_IMPORT_PATH = #/home/luca/Lavoro/ProveQML/UsefulOBJ

# If your application uses the Qt Mobility libraries, uncomment the following
# lines and add the respective components to the MOBILITY variable.
# CONFIG += mobility
# MOBILITY +
INCLUDEPATH +=  Plot \
                Libcpp \
                ../../MGlobal \
                ../Plot \
                ../Source/Libcpp \
                ../Source/Plot \
                ../Source/Plot/Tools \
                ../../Source/QML \
                ../../Source/QML/Tools

# The .cpp file which was generated for your project. Feel free to hack it.
SOURCES += main.cpp \
    WaveFormTest.cpp \
    ../Source/Libcpp/SampledSignals.cpp \
    ../Source/Libcpp/SimpleTCPChannel.cpp \
    ../Source/Libcpp/SimpleTCPClient.cpp \
    ../Source/Plot/Tools/dcursor.cpp \
    ../Source/Plot/AxisSettings.cpp \
    ../Source/Plot/Plot2D.cpp \
    ../Source/Plot/Plot2DTCPClient.cpp \
    ../Source/Plot/PlotGeometries.cpp \
    ../Source/Plot/PlotTransforms.cpp \    
    ../../MGlobal/msignal.cpp


# Installation path
# target.path =

# Please do not modify the following two lines. Required for deployment.
include(qtquick2applicationviewer/qtquick2applicationviewer.pri)
qtcAddDeployment()

HEADERS += \
    WaveFormTest.h \
    ../Source/Libcpp/SampledSignals.h \
    ../Source/Libcpp/SimpleTCPChannel.h \
    ../Source/Libcpp/SimpleTCPClient.h \
    ../Source/Libcpp/Vect.h \
    ../Source/Plot/Tools/dcursor.h \
    ../Source/Plot/AxisSettings.h \
    ../Source/Plot/Plot2D.h \
    ../Source/Plot/Plot2DTCPClient.h \
    ../Source/Plot/PlotGeometries.h \
    ../Source/Plot/PlotTransforms.h \
    ../../MGlobal/msignal.h


OTHER_FILES += \
    ../Source/QML/Tools/DHAxes.qml \
    ../Source/QML/Tools/DVAxes.qml \
    ../Source/QML/Tools/MCursor.qml \
    ../Source/QML/Tools/MXYCursor.qml \
    ../Source/QML/MPlot2D.qml \
    ../Source/QML/Tools/MCursorX.qml \
    ../Source/QML/Tools/MCursorY.qml \
    ../Source/QML/Tools/MZoomer.qml \
    ../Source/QML/MPlot2DRealTime.qml \
    ../Source/QML/Models/FrameModel.qml \
    ../Source/QML/Models/MarkerModel.qml \
    ../Source/QML/Models/PlotModel.qml

DISTFILES += \
    ../Source/QML/Tools/MColorMap.qml \
    ../Source/QML/Tools/MColorStrip.qml \
    ../Source/QML/Models/ParameterModel.qml \
    ../Source/QML/Models/TrackModel.qml







