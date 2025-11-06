#ifndef OBJECTVIEWER_APPCONTROLLER_H
#define OBJECTVIEWER_APPCONTROLLER_H

#include <QMainWindow>
#include "MainWindow.h"
#include "Scene.h"

class AppController : public QObject {
Q_OBJECT

public:
    AppController();
    ~AppController() override;

private:
    MainWindow* mainWindow;
    Scene* scene;
};

#endif //OBJECTVIEWER_APPCONTROLLER_H