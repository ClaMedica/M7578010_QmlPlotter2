# Add more folders to ship with the application, here
folder_01.source = qml/QmlPlotter2
folder_01.target = qml
DEPLOYMENTFOLDERS = folder_01

# Additional import path used to resolve QML modules in Creator's code model
QML_IMPORT_PATH =

# If your application uses the Qt Mobility libraries, uncomment the following
# lines and add the respective components to the MOBILITY variable.
# CONFIG += mobility
# MOBILITY +=

# The .cpp file which was generated for your project. Feel free to hack it.
SOURCES += main.cpp \
    WaveFormTest.cpp \
    SimpleTCPChannel.cpp \
    SimpleTCPClient.cpp \
    Graph2D.cpp \
    AxisSettings.cpp \
    Plot2D.cpp \
    PlotGeometries.cpp \
    PlotTransforms.cpp

# Installation path
# target.path =

# Please do not modify the following two lines. Required for deployment.
include(qtquick2applicationviewer/qtquick2applicationviewer.pri)
qtcAddDeployment()

HEADERS += \
    WaveFormTest.h \
    Vect.h \
    SimpleTCPChannel.h \
    SimpleTCPClient.h \
    Graph2D.h \
    AxisSettings.h \
    Plot2D.h \
    PlotGeometries.h \
    PlotTransforms.h

OTHER_FILES += \
    qml/QmlPlotter2/Plot2D.qml
