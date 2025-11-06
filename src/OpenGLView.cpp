#include "OpenGLView.h"
#include <QOpenGLContext>
#include <QMouseEvent>
#include <QKeyEvent>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

OpenGLView::OpenGLView(Scene* scene) : scene(scene), shaderProgram(nullptr), shaderManager(nullptr) {
    setFocusPolicy(Qt::StrongFocus);
}

OpenGLView::~OpenGLView() {
    makeCurrent();
    if (shaderProgram) {
        delete shaderProgram;
    }
    if (shaderManager) {
        delete shaderManager;
    }
    doneCurrent();
}

void OpenGLView::initializeGL() {
    initializeOpenGLFunctions();
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glEnable(GL_DEPTH_TEST);

    shaderManager = new ShaderManager();
    shaderProgram = shaderManager->loadShader("shaders/vertexShader.glsl", "shaders/fragmentShader.glsl");

    if (!shaderProgram) {
        std::cerr << "Failed to load shaders" << std::endl;
        exit(1);
    }

    shaderProgram->bind();
    projectionMatrix.setToIdentity();
    projectionMatrix.perspective(45.0f, float(width()) / height(), 0.1f, 100.0f);
    shaderProgram->setUniformValue("projection", projectionMatrix);

    viewMatrix.setToIdentity();
    viewMatrix.translate(0, 0, -3);
    shaderProgram->setUniformValue("view", viewMatrix);

    shaderProgram->release();

    // Initialize all objects
    for (ObjectData* object : scene->getObjects()) {
        object->setupMesh();
    }
}

void OpenGLView::resizeGL(int w, int h) {
    projectionMatrix.setToIdentity();
    projectionMatrix.perspective(45.0f, float(w) / h, 0.1f, 100.0f);
    if (shaderProgram && shaderProgram->isLinked()) {
        shaderProgram->bind();
        shaderProgram->setUniformValue("projection", projectionMatrix);
        shaderProgram->release();
    }
    glViewport(0, 0, w, h);
}

void OpenGLView::paintGL() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (!shaderProgram || !shaderProgram->isLinked()) {
        std::cerr << "Shader program not linked or null" << std::endl;
        return;
    }

    shaderProgram->bind();

    // Set lighting uniforms
    glm::vec3 lightPos(1.2f, 1.0f, 2.0f);
    shaderProgram->setUniformValue("lightPos", lightPos.x, lightPos.y, lightPos.z);

    // Set view position uniform (camera position)
    glm::vec3 viewPos = glm::vec3(0.0f, 0.0f, 3.0f); // Example camera position
    shaderProgram->setUniformValue("viewPos", viewPos.x, viewPos.y, viewPos.z);

    for (ObjectData* object : scene->getObjects()) {
        glBindVertexArray(object->vao);

        // Model matrix
        QMatrix4x4 modelMatrix;
        modelMatrix.setToIdentity();
        shaderProgram->setUniformValue("model", modelMatrix);

        // Material properties
        shaderProgram->setUniformValue("material.ambient", object->material.ambient.r, object->material.ambient.g, object->material.ambient.b);
        shaderProgram->setUniformValue("material.diffuse", object->material.diffuse.r, object->material.diffuse.g, object->material.diffuse.b);
        shaderProgram->setUniformValue("material.specular", object->material.specular.r, object->material.specular.g, object->material.specular.b);
        shaderProgram->setUniformValue("material.shininess", object->material.shininess);

        glDrawElements(GL_TRIANGLES, object->indices.size(), GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }

    shaderProgram->release();
}