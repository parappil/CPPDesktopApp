#ifndef OBJECTVIEWER_SHADERMANAGER_H
#define OBJECTVIEWER_SHADERMANAGER_H

#include <QOpenGLShaderProgram>

class ShaderManager {
public:
    QOpenGLShaderProgram* loadShader(const char* vertexShaderPath, const char* fragmentShaderPath);
};

#endif // OBJECTVIEWER_SHADERMANAGER_H