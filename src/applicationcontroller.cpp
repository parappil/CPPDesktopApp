#include "include/applicationcontroller.h"

ApplicationController::ApplicationController() {
    sceneManager = new SceneManager();
    mainWindow = new MainWindow(sceneManager);
    mainWindow->show();
}

ApplicationController::~ApplicationController() {
    delete mainWindow;
    delete sceneManager;
}