**1. `CMakeLists.txt`**
```cmake
cmake_minimum_required(VERSION 3.15)
project(ObjectViewer)

set(CMAKE_CXX_STANDARD 14)

find_package(OpenGL REQUIRED)
find_package(Qt5 COMPONENTS Core Gui Widgets OpenGL REQUIRED)

include_directories(${OPENGL_INCLUDE_DIR})
include_directories(${Qt5Core_INCLUDE_DIRS})
include_directories(${Qt5Gui_INCLUDE_DIRS})
include_directories(${Qt5Widgets_INCLUDE_DIRS})
include_directories(${Qt5OpenGL_INCLUDE_DIRS})
# GLM
include_directories(libs/glm)

set(CMAKE_PREFIX_PATH /opt/homebrew/opt/qt@5)

set(SOURCE_FILES
        main.cpp
        src/AppController.cpp
        src/MainWindow.cpp
        src/OpenGLView.cpp
        src/ObjectData.cpp
        src/Scene.cpp
        src/ShaderManager.cpp
)

add_executable(ObjectViewer ${SOURCE_FILES}
        ${CMAKE_CURRENT_SOURCE_DIR}/src/ObjectViewer.rc
        ${CMAKE_CURRENT_SOURCE_DIR}/src/ObjectViewer.icns
        )

target_link_libraries(ObjectViewer
        ${OPENGL_LIBRARIES}
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        Qt5::OpenGL
)

set_target_properties(ObjectViewer PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_ICON_FILE ${CMAKE_CURRENT_SOURCE_DIR}/src/ObjectViewer.icns
)

install(TARGETS ObjectViewer
        BUNDLE DESTINATION .
)

```

**2. `main.cpp`**
```cpp
#include <QApplication>
#include "src/AppController.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    AppController controller;
    return a.exec();
}
```

**3. `src/AppController.h`**
```cpp
#ifndef OBJECTVIEWER_APPCONTROLLER_H
#define OBJECTVIEWER_APPCONTROLLER_H

#include <QMainWindow>
#include "MainWindow.h"
#include "Scene.h"

class AppController : public QObject {
Q_OBJECT

public:
    AppController();
    ~AppController() override;

private:
    MainWindow* mainWindow;
    Scene* scene;
};

#endif //OBJECTVIEWER_APPCONTROLLER_H
```

**4. `src/AppController.cpp`**
```cpp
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
```

**5. `src/MainWindow.h`**
```cpp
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
```

**6. `src/MainWindow.cpp`**
```cpp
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
```

**7. `src/OpenGLView.h`**
```cpp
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
```

**8. `src/OpenGLView.cpp`**
```cpp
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

```

**9. `src/ObjectData.h`**
```cpp
#ifndef OBJECTVIEWER_OBJECTDATA_H
#define OBJECTVIEWER_OBJECTDATA_H

#include <vector>
#include <QOpenGLFunctions>
#include <glm/glm.hpp>

class ObjectData : protected QOpenGLFunctions {
public:
    ObjectData(const std::vector<float>& vertices, const std::vector<unsigned int>& indices, const std::vector<float>& normals);
    ~ObjectData() override;

    const std::vector<float>& getVertices() const;
    const std::vector<unsigned int>& getIndices() const;
    const std::vector<float>& getNormals() const;

    // Material properties
    struct Material {
        glm::vec3 ambient;
        glm::vec3 diffuse;
        glm::vec3 specular;
        float shininess;
    };
    Material material;

    GLuint vao; // Vertex Array Object
    GLuint vbo; // Vertex Buffer Object
    GLuint ebo; // Element Buffer Object
    GLuint nbo; // Normal Buffer Object

    void setupMesh();

private:
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    std::vector<float> normals;
};

#endif //OBJECTVIEWER_OBJECTDATA_H
```

**10. `src/ObjectData.cpp`**
```cpp
#include "ObjectData.h"
#include <iostream>

ObjectData::ObjectData(const std::vector<float>& vertices, const std::vector<unsigned int>& indices, const std::vector<float>& normals)
        : vertices(vertices), indices(indices), normals(normals) {
}

ObjectData::~ObjectData() {
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);
    glDeleteBuffers(1, &nbo);
}

const std::vector<float>& ObjectData::getVertices() const {
    return vertices;
}

const std::vector<unsigned int>& ObjectData::getIndices() const {
    return indices;
}

const std::vector<float>& ObjectData::getNormals() const {
    return normals;
}

void ObjectData::setupMesh() {
    initializeOpenGLFunctions();

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glGenBuffers(1, &ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    glGenBuffers(1, &nbo);
    glBindBuffer(GL_ARRAY_BUFFER, nbo);
    glBufferData(GL_ARRAY_BUFFER, normals.size() * sizeof(float), normals.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}
```

**11. `src/Scene.h`**
```cpp
#ifndef OBJECTVIEWER_SCENE_H
#define OBJECTVIEWER_SCENE_H

#include <vector>
#include "ObjectData.h"

class Scene {
public:
    Scene();
    ~Scene() override;

    void addObject(ObjectData* object);
    void removeObject(ObjectData* object);
    const std::vector<ObjectData*>& getObjects() const;

private:
    std::vector<ObjectData*> objects;
};

#endif // OBJECTVIEWER_SCENE_H
```

**12. `src/Scene.cpp`**
```cpp
#include "Scene.h"

Scene::Scene() {}

Scene::~Scene() {
    for (ObjectData* object : objects) {
        delete object;
    }
    objects.clear();
}

void Scene::addObject(ObjectData* object) {
    objects.push_back(object);
}

void Scene::removeObject(ObjectData* object) {
    for (size_t i = 0; i < objects.size(); ++i) {
        if (objects[i] == object) {
            delete object;
            objects.erase(objects.begin() + i);
            return;
        }
    }
}

const std::vector<ObjectData*>& Scene::getObjects() const {
    return objects;
}
```

**13. `src/ShaderManager.h`**
```cpp
#ifndef OBJECTVIEWER_SHADERMANAGER_H
#define OBJECTVIEWER_SHADERMANAGER_H

#include <QOpenGLShaderProgram>

class ShaderManager {
public:
    QOpenGLShaderProgram* loadShader(const char* vertexShaderPath, const char* fragmentShaderPath);
};

#endif // OBJECTVIEWER_SHADERMANAGER_H
```

**14. `src/ShaderManager.cpp`**
```cpp
#include "ShaderManager.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

QOpenGLShaderProgram* ShaderManager::loadShader(const char* vertexShaderPath, const char* fragmentShaderPath) {
    QOpenGLShaderProgram* shaderProgram = new QOpenGLShaderProgram();

    QFile vertexShaderFile(vertexShaderPath);
    if (!vertexShaderFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Could not open vertex shader file:" << vertexShaderPath;
        delete shaderProgram;
        return nullptr;
    }

    QTextStream vertexShaderStream(&vertexShaderFile);
    QString vertexShaderSource = vertexShaderStream.readAll();
    vertexShaderFile.close();

    QFile fragmentShaderFile(fragmentShaderPath);
    if (!fragmentShaderFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Could not open fragment shader file:" << fragmentShaderPath;
        delete shaderProgram;
        return nullptr;
    }

    QTextStream fragmentShaderStream(&fragmentShaderFile);
    QString fragmentShaderSource = fragmentShaderStream.readAll();
    fragmentShaderFile.close();

    if (!shaderProgram->addShaderFromSourceCode(QOpenGLShader::Vertex, vertexShaderSource)) {
        qDebug() << "Could not compile vertex shader:" << shaderProgram->log();
        delete shaderProgram;
        return nullptr;
    }

    if (!shaderProgram->addShaderFromSourceCode(QOpenGLShader::Fragment, fragmentShaderSource)) {
        qDebug() << "Could not compile fragment shader:" << shaderProgram->log();
        delete shaderProgram;
        return nullptr;
    }

    shaderProgram->link();
    if (!shaderProgram->isLinked()) {
        qDebug() << "Could not link shader program:" << shaderProgram->log();
        delete shaderProgram;
        return nullptr;
    }

    return shaderProgram;
}
```

**15. `shaders/vertexShader.glsl`**
```glsl
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

out vec3 FragPos;
out vec3 Normal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;

    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
```

**16. `shaders/fragmentShader.glsl`**
```glsl
#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;

uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 lightColor;
uniform vec3 objectColor;

uniform struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
} material;

void main()
{
    // Ambient
    vec3 ambient = material.ambient;

    // Diffuse
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = material.diffuse * diff;

    // Specular
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 specular = material.specular * spec;

    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, 1.0);
}
```

**17. `src/ObjectViewer.rc`**
```rc
IDI_ICON1               ICON    DISCARDABLE     "ObjectViewer.ico"
```

**18. `src/ObjectViewer.icns`**(This is a placeholder - you'll need an actual .icns file)
```
<<Binary ICNS data>>
```

**19. `libs/glm/glm.hpp`** (This should contain the GLM library - too large to include here directly. You should download GLM and place the glm directory within the libs directory)

**Explanation and Instructions:**

1.  **Project Structure:** Create a project directory with the following structure:
    ```
    ObjectViewer/
    ├── CMakeLists.txt
    ├── main.cpp
    ├── src/
    │   ├── AppController.cpp
    │   ├── AppController.h
    │   ├── MainWindow.cpp
    │   ├── MainWindow.h
    │   ├── OpenGLView.cpp
    │   ├── OpenGLView.h
    │   ├── ObjectData.cpp
    │   ├── ObjectData.h
    │   ├── Scene.cpp
    │   ├── Scene.h
    │   ├── ShaderManager.cpp
    │   ├── ShaderManager.h
    │   └── ObjectViewer.icns
    ├── shaders/
    │   ├── fragmentShader.glsl
    │   └── vertexShader.glsl
    └── libs/
        └── glm/ (GLM header files)
    ```

2.  **GLM Library:** Download the GLM library (OpenGL Mathematics) from  [https://glm.g-truc.net/](https://glm.g-truc.net/) and place the `glm` directory inside the `libs` directory. The `glm.hpp` file should be at `libs/glm/glm.hpp`.

3.  **ObjectViewer.icns:** Replace `<<Binary ICNS data>>` in `src/ObjectViewer.icns` with an actual macOS icon file. You can create one using image editing software like GIMP or Photoshop and convert it to the `.icns` format.

4.  **CMake:** Use CMake to generate the Xcode project or Makefiles.
    ```bash
    mkdir build
    cd build
    cmake ..
    make  # Or open the generated Xcode project
    ```

5.  **Running the Application:**  After building, you'll find the application bundle in the `build` directory (or within the Xcode project's build location). Run the application to see the 3D cube.

6. **Code Signing:** Sign the application so it runs properly on macOS

**Key Points:**

*   **OpenGL Initialization:** The `initializeGL` function in `OpenGLView` sets up the OpenGL context, loads the shaders, and initializes the vertex buffers.
*   **Rendering:** The `paintGL` function performs the rendering. It clears the screen, binds the shader program, sets the model-view-projection matrices, and draws the cube.
*   **Shader Loading:** The `ShaderManager` class handles the loading and compilation of the shader programs.  Ensure the shader paths are correct.
*   **Object Data:** The `ObjectData` class stores the vertex data, indices, and normals for the 3D object. The `setupMesh` function creates the vertex array object (VAO) and vertex buffer objects (VBOs).
*   **Error Handling:**  Basic error handling is included (shader loading, etc.), but production code should have more robust error checking.
*   **Dependencies:** This code relies on Qt and OpenGL. Make sure these are installed correctly on your macOS system.
*   **Camera:** The camera is currently static, but you can easily add camera controls by modifying the view matrix based on user input.

This complete example provides a basic framework for displaying 3D objects in a macOS application using C++, Qt, and OpenGL. You can extend it by adding more complex objects, textures, lighting effects, and user interactions. I've focused on creating a functional and well-structured example that adheres to the architecture document and demonstrates best practices.