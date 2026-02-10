QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets network webenginewidgets svgwidgets
CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    accdeletingv.cpp \
    acceptionscreendelete.cpp \
    acceptionuserdelete.cpp \
    changeuserdialog.cpp \
    customwebengineview.cpp \
    errordialog.cpp \
    loginwidget.cpp \
    main.cpp \
    mainwindow.cpp \
    mapsidebar.cpp \
    mapwidget.cpp \
    network.cpp \
    newscreendialog.cpp \
    newuserdialog.cpp \
    pinelement.cpp \
    progressdialog.cpp \
    savenewtmpdialog.cpp \
    savescheduledialog.cpp \
    scheduler.cpp \
    schedulersidebar.cpp \
    schedulerwidget.cpp \
    screenlabel.cpp \
    screenwidget.cpp \
    searchwindow.cpp \
    serversettingsdialog.cpp \
    settingswidget.cpp \
    statisticswidget.cpp \
    templatesidebar.cpp \
    templateslist.cpp \
    templatewidget.cpp \
    userinfo.cpp \
    videoinfo.cpp \
    videoinfosmall.cpp \
    videowidget.cpp

HEADERS += \
    accdeletingv.h \
    acceptionscreendelete.h \
    acceptionuserdelete.h \
    changeuserdialog.h \
    customwebengineview.h \
    errordialog.h \
    loginwidget.h \
    mainwindow.h \
    mapsidebar.h \
    mapwidget.h \
    network.h \
    newscreendialog.h \
    newuserdialog.h \
    pinelement.h \
    progressdialog.h \
    savenewtmpdialog.h \
    savescheduledialog.h \
    scheduler.h \
    schedulersidebar.h \
    schedulerwidget.h \
    screenlabel.h \
    screenwidget.h \
    searchwindow.h \
    serversettingsdialog.h \
    settingswidget.h \
    statisticswidget.h \
    templatesidebar.h \
    templateslist.h \
    templatewidget.h \
    userinfo.h \
    videoinfo.h \
    videoinfosmall.h \
    videowidget.h

FORMS += \
    accdeletingv.ui \
    acceptionscreendelete.ui \
    acceptionuserdelete.ui \
    changeuserdialog.ui \
    errordialog.ui \
    mainwindow.ui \
    newscreendialog.ui \
    newuserdialog.ui \
    progressdialog.ui \
    savenewtmpdialog.ui \
    savescheduledialog.ui \
    searchwindow.ui \
    serversettingsdialog.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc
