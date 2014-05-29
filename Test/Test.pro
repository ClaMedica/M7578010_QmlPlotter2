# Add more folders to ship with the application, here
folder_01.source = qml/Test
folder_01.target = qml
DEPLOYMENTFOLDERS = folder_01

# Additional import path used to resolve QML modules in Creator's code model
QML_IMPORT_PATH =

# The .cpp file which was generated for your project. Feel free to hack it.
SOURCES += main.cpp \
    ../Source/CPP/Libcpp/SampledSignals.cpp \
    ../Source/CPP/Libcpp/SimpleTCPChannel.cpp \
    ../Source/CPP/Libcpp/SimpleTCPClient.cpp \
    ../Source/CPP/Plot/AxisSettings.cpp \
    ../Source/CPP/Plot/Plot2D.cpp \
    ../Source/CPP/Plot/Plot2DTCPClient.cpp \
    ../Source/CPP/Plot/PlotGeometries.cpp \
    ../Source/CPP/Plot/PlotTransforms.cpp \
    ../Source/CPP/Plot/Tools/dcursor.cpp \
    WaveFormTest.cpp

# Installation path
# target.path =

# Please do not modify the following two lines. Required for deployment.
include(qtquick2applicationviewer/qtquick2applicationviewer.pri)
qtcAddDeployment()

HEADERS += \
    ../Source/CPP/Libcpp/SampledSignals.h \
    ../Source/CPP/Libcpp/SimpleTCPChannel.h \
    ../Source/CPP/Libcpp/SimpleTCPClient.h \
    ../Source/CPP/Libcpp/Vect.h \
    ../Source/CPP/Plot/AxisSettings.h \
    ../Source/CPP/Plot/Plot2D.h \
    ../Source/CPP/Plot/Plot2DTCPClient.h \
    ../Source/CPP/Plot/PlotGeometries.h \
    ../Source/CPP/Plot/PlotTransforms.h \
    ../Source/CPP/Plot/Tools/dcursor.h \
    WaveFormTest.h

OTHER_FILES += \
    ../Source/QML/MPlot2D.qml \
    ../Source/QML/QmlPlot2DRealTime.qml \
    ../Source/QML/Tools/DHAxes.qml \
    ../Source/QML/Tools/DVAxes.qml \
    ../Source/QML/Tools/MCursor.qml \
    qml/Test/main.qml


unix:INCLUDEPATH += "../Source/CPP/Libcpp"\
                    "../Source/CPP/Plot"
