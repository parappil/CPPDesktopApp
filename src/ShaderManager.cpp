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