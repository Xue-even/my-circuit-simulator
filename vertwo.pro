QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Ammeter.cpp \
    CircuitComponent.cpp \
    CircuitEditor.cpp \
    CircuitScene.cpp \
    CircuitSolver.cpp \
    LightBulb.cpp \
    PowerSupply.cpp \
    SlidingRheostat.cpp \
    Switch.cpp \
    Voltmeter.cpp \
    Wire.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    Ammeter.h \
    CircuitComponent.h \
    CircuitEditor.h \
    CircuitScene.h \
    CircuitSolver.h \
    LightBulb.h \
    PowerSupply.h \
    SlidingRheostat.h \
    Switch.h \
    Voltmeter.h \
    Wire.h \
    mainwindow.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES +=
