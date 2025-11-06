#include "MainWindow.h"
#include <QDockWidget>

MainWindow::MainWindow(Scene* scene) : scene(scene) {
    openGLView = new OpenGLView(scene);
    setCentralWidget(openGLView);

    resize(800, 600);
    setWindowTitle("3D Object Viewer");
}

MainWindow::~MainWindow() {
    delete openGLView;
}