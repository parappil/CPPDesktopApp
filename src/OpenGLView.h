#ifndef OBJECTVIEWER_OPENGLVIEW_H
#define OBJECTVIEWER_OPENGLVIEW_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QMatrix4x4>
#include "Scene.h"
#include "ShaderManager.h"

class OpenGLView : public QOpenGLWidget, protected QOpenGLFunctions {
Q_OBJECT

public:
    OpenGLView(Scene* scene);
    ~OpenGLView() override;

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

private:
    Scene* scene;
    QOpenGLShaderProgram* shaderProgram;
    ShaderManager* shaderManager;
    QMatrix4x4 projectionMatrix;
    QMatrix4x4 viewMatrix;

    void initializeShaders();
};

#endif // OBJECTVIEWER_OPENGLVIEW_H