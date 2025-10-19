QT += gui qml quick3d quickcontrols2
CONFIG += c++14

TEMPLATE = app
TARGET = FigureManagerApp

SOURCES += main.cpp \
    cameracontroller.cpp \
    scenemanager.cpp \
    shape.cpp \
    shapesmodel.cpp

HEADERS += \
    cameracontroller.h \
    scenemanager.h \
    shape.h \
    shapesmodel.h

RESOURCES += qml.qrc

LIBS += -pthread

DISTFILES +=
