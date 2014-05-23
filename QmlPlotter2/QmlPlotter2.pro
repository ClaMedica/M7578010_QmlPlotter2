# Add more folders to ship with the application, here
folder_01.source = qml/QmlPlotter2
folder_01.target = qml
DEPLOYMENTFOLDERS = folder_01

# Additional import path used to resolve QML modules in Creator's code model
QML_IMPORT_PATH = /home/luca/Lavoro/ProveQML/UsefulOBJ\
                /home/luca/Lavoro/Progetto Doppler/QmlPlotter2

# If your application uses the Qt Mobility libraries, uncomment the following
# lines and add the respective components to the MOBILITY variable.
# CONFIG += mobility
# MOBILITY +
INCLUDEPATH +=  Plot \
                Libcpp

# The .cpp file which was generated for your project. Feel free to hack it.
SOURCES += main.cpp \
    WaveFormTest.cpp \
    Plot/PlotTransforms.cpp \
    Plot/PlotGeometries.cpp \
    Plot/Plot2DTCPClient.cpp \
    Plot/Plot2D.cpp \
    Plot/AxisSettings.cpp \
    Libcpp/SimpleTCPClient.cpp \
    Libcpp/SimpleTCPChannel.cpp \
    Libcpp/SampledSignals.cpp \
    Plot/Tools/dcursor.cpp \
    ../../MGlobal/mtrack.cpp

# Installation path
# target.path =

# Please do not modify the following two lines. Required for deployment.
include(qtquick2applicationviewer/qtquick2applicationviewer.pri)
qtcAddDeployment()

HEADERS += \
    WaveFormTest.h \
    Plot/PlotGeometries.h \
    Plot/Plot2DTCPClient.h \
    Plot/Plot2D.h \
    Plot/AxisSettings.h \
    Plot/PlotTransforms.h \
    Libcpp/SimpleTCPClient.h \
    Libcpp/SimpleTCPChannel.h \
    Libcpp/SampledSignals.h \
    Libcpp/Vect.h \
    Plot/Tools/dcursor.h \
    ../../MGlobal/global.h \
    ../../MGlobal/mtrack.h

OTHER_FILES += \
    qml/QmlPlotter2/DVAxes.qml \
    qml/QmlPlotter2/QmlPlot2DRealTime.qml





