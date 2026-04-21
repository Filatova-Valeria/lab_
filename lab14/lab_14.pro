QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    amperson.cpp \
    main.cpp \
    mainwindow.cpp \
    passform.cpp \
    person.cpp \
    ruperson.cpp

HEADERS += \
    amperson.h \
    mainwindow.h \
    passform.h \
    person.h \
    ruperson.h

FORMS += \
    mainwindow.ui \
    passform.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc

DISTFILES += \
    build/Desktop-Debug/data.txt \
    img_res/icon-profile-1.png \
    img_res/icon-profile-2.png \
    img_res/icon-profile-3.png
