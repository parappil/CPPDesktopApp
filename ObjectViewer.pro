QT += core gui opengl widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = ObjectViewer
TEMPLATE = app

SOURCES += main.cpp \
    src/applicationcontroller.cpp \
    src/mainwindow.cpp \
    src/glwidget.cpp \
    src/scenemanager.cpp \
    src/objectloader.cpp \
    src/renderer.cpp \
    src/cameracontroller.cpp \
    src/math/matrix4x4.cpp \
    src/math/vector3.cpp

HEADERS += include/applicationcontroller.h \
    include/mainwindow.h \
    include/glwidget.h \
    include/scenemanager.h \
    include/objectloader.h \
    include/renderer.h \
    include/cameracontroller.h \
    include/math/matrix4x4.h \
    include/math/vector3.h \
    include/objectdata.h

RESOURCES += \
    resources.qrc

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

CONFIG += c++14