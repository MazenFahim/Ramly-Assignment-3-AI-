QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    AI.cpp \
    Game1.cpp \
    Game2.cpp \
    Game3.cpp \
    Game4.cpp \
    Game5.cpp \
    Game6.cpp \
    Game7.cpp \
    Game8.cpp \
    Game9.cpp \
    Game10.cpp \
    Game11.cpp \
    Game13.cpp \
    Instructions.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    AI.h \
    BaseHeaders.h \
    BoardGame_Classes.h \
    Game1.h \
    Game2.h \
    Game3.h \
    Game4.h \
    Game5.h \
    Game6.h \
    Game7.h \
    Game8.h \
    Game9.h \
    Game10.h \
    Game11.h \
    Game13.h \
    GameBase.h \
    Instructions.h \
    mainwindow.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    dic.txt
