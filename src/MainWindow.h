#ifndef OBJECTVIEWER_MAINWINDOW_H
#define OBJECTVIEWER_MAINWINDOW_H

#include <QMainWindow>
#include "OpenGLView.h"
#include "Scene.h"

class MainWindow : public QMainWindow {
Q_OBJECT

public:
    MainWindow(Scene* scene);
    ~MainWindow() override;

private:
    OpenGLView* openGLView;
    Scene* scene;
};

#endif // OBJECTVIEWER_MAINWINDOW_H