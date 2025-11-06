#include "AppController.h"
#include "ObjectData.h"
#include <iostream>

AppController::AppController() {
    scene = new Scene();

    // Define cube vertices, indices, and normals
    std::vector<float> cubeVertices = {
            -0.5f, -0.5f, -0.5f,
            0.5f, -0.5f, -0.5f,
            0.5f, 0.5f, -0.5f,
            -0.5f, 0.5f, -0.5f,
            -0.5f, -0.5f, 0.5f,
            0.5f, -0.5f, 0.5f,
            0.5f, 0.5f, 0.5f,
            -0.5f, 0.5f, 0.5f
    };

    std::vector<unsigned int> cubeIndices = {
            0, 1, 2, 2, 3, 0,
            1, 5, 6, 6, 2, 1,
            5, 4, 7, 7, 6, 5,
            4, 0, 3, 3, 7, 4,
            4, 5, 1, 1, 0, 4,
            3, 2, 6, 6, 7, 3
    };

    // Example normals (simplified for demonstration)
    std::vector<float> cubeNormals = {
            0.0f, 0.0f, -1.0f,
            0.0f, 0.0f, -1.0f,
            0.0f, 0.0f, -1.0f,
            0.0f, 0.0f, -1.0f,
            0.0f, 0.0f, 1.0f,
            0.0f, 0.0f, 1.0f,
            0.0f, 0.0f, 1.0f,
            0.0f, 0.0f, 1.0f,
    };

    ObjectData* cube = new ObjectData(cubeVertices, cubeIndices, cubeNormals);
    scene->addObject(cube);
    cube->material.ambient = glm::vec3(0.2f, 0.2f, 0.2f);
    cube->material.diffuse = glm::vec3(0.8f, 0.8f, 0.8f);
    cube->material.specular = glm::vec3(0.5f, 0.5f, 0.5f);
    cube->material.shininess = 32.0f;

    mainWindow = new MainWindow(scene);
    mainWindow->show();
}

AppController::~AppController() {
    delete mainWindow;
    delete scene;
}