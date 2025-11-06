#ifndef SCENEMANAGER_H
#define SCENEMANAGER_H

#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include "include/objectloader.h"
#include "include/cameracontroller.h"

class SceneManager : protected QOpenGLFunctions {
public:
    SceneManager();
    ~SceneManager() override;

    void init(QOpenGLShaderProgram* shaderProgram);
    void render();
    void resize(int w, int h);

private:
    ObjectLoader* objectLoader;
    CameraController* cameraController;
    QOpenGLShaderProgram* shaderProgram;

    unsigned int VBO, VAO, EBO;
    int indicesSize;
};

#endif // SCENEMANAGER_H