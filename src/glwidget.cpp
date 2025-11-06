#include "include/glwidget.h"
#include <QOpenGLContext>
#include <QMatrix4x4>
#include <QKeyEvent>
#include <QDebug>

GLWidget::GLWidget(SceneManager* sceneManager, QWidget *parent) :
        QOpenGLWidget(parent), sceneManager(sceneManager)
{
    QSurfaceFormat format;
    format.setRenderableType(QSurfaceFormat::OpenGL);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setVersion(4, 1);
    setFormat(format);
}

GLWidget::~GLWidget() {
    makeCurrent();
    doneCurrent();
}

void GLWidget::initializeGL() {
    initializeOpenGLFunctions();

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    shaderProgram = new QOpenGLShaderProgram();
    shaderProgram->addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/vertex.glsl");
    shaderProgram->addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/fragment.glsl");
    shaderProgram->link();

    sceneManager->init(shaderProgram);
}

void GLWidget::resizeGL(int w, int h) {
    glViewport(0, 0, w, h);
    sceneManager->resize(w,h);
}

void GLWidget::paintGL() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    sceneManager->render();
}