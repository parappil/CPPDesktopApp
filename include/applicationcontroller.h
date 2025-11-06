#ifndef APPLICATIONCONTROLLER_H
#define APPLICATIONCONTROLLER_H

#include <QMainWindow>
#include "include/mainwindow.h"
#include "include/scenemanager.h"

class ApplicationController : public QObject {
    Q_OBJECT

public:
    ApplicationController();
    ~ApplicationController() override;

private:
    MainWindow* mainWindow;
    SceneManager* sceneManager;
};

#endif // APPLICATIONCONTROLLER_H