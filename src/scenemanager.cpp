#include "include/scenemanager.h"
#include <QDebug>

SceneManager::SceneManager() : objectLoader(new ObjectLoader()), cameraController(new CameraController()) {
}

SceneManager::~SceneManager() {
    delete objectLoader;
    delete cameraController;
}

void SceneManager::init(QOpenGLShaderProgram* shaderProgram) {
    initializeOpenGLFunctions();
    this->shaderProgram = shaderProgram;

    float vertices[] = {
            -0.5f, -0.5f, -0.5f,
            0.5f, -0.5f, -0.5f,
            0.5f,  0.5f, -0.5f,
            -0.5f,  0.5f, -0.5f,
            -0.5f, -0.5f,  0.5f,
            0.5f, -0.5f,  0.5f,
            0.5f,  0.5f,  0.5f,
            -0.5f,  0.5f,  0.5f
    };

    unsigned int indices[] = {
            0, 1, 3, // first triangle
            1, 2, 3,  // second triangle
            4,5,7,
            5,6,7,
            0,4,1,
            4,5,1,
            2,3,6,
            3,7,6,
            0,4,3,
            4,7,3,
            1,5,2,
            5,6,2
    };

    indicesSize = sizeof(indices) / sizeof(indices[0]);

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void SceneManager::render() {
    shaderProgram->bind();

    QMatrix4x4 projectionMatrix = cameraController->getProjectionMatrix();
    QMatrix4x4 viewMatrix = cameraController->getViewMatrix();
    QMatrix4x4 modelMatrix;
    shaderProgram->setUniformValue("projection", projectionMatrix);
    shaderProgram->setUniformValue("view", viewMatrix);
    shaderProgram->setUniformValue("model", modelMatrix);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indicesSize, GL_UNSIGNED_INT, 0);

    shaderProgram->release();
}

void SceneManager::resize(int w, int h) {
    cameraController->setAspectRatio((float)w / h);
}