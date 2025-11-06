#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include "include/glwidget.h"
#include "include/scenemanager.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(SceneManager* sceneManager);
    ~MainWindow() override;

private:
    GLWidget* glWidget;
    SceneManager* sceneManager;
    QWidget* centralWidget;
    QVBoxLayout* mainLayout;
};

#endif // MAINWINDOW_H