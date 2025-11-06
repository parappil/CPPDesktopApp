#include "include/cameracontroller.h"
#include <QOpenGLFunctions>
#include <QVector3D>

CameraController::CameraController() : position(0.0f, 0.0f, 3.0f), pitch(0.0f), yaw(0.0f), roll(0.0f), aspectRatio(1.0f), fov(45.0f), nearPlane(0.1f), farPlane(100.0f) {
    updateViewMatrix();
    updateProjectionMatrix();
}

CameraController::~CameraController() {}

QMatrix4x4 CameraController::getViewMatrix() {
    return viewMatrix;
}

QMatrix4x4 CameraController::getProjectionMatrix() {
    return projectionMatrix;
}

void CameraController::setPosition(const Vector3& position) {
    this->position = position;
    updateViewMatrix();
}

void CameraController::setRotation(float pitch, float yaw, float roll) {
    this->pitch = pitch;
    this->yaw = yaw;
    this->roll = roll;
    updateViewMatrix();
}

void CameraController::setAspectRatio(float ratio) {
    this->aspectRatio = ratio;
    updateProjectionMatrix();
}

void CameraController::updateViewMatrix() {
    QMatrix4x4 matrix;
    matrix.rotate(pitch, QVector3D(1, 0, 0));
    matrix.rotate(yaw, QVector3D(0, 1, 0));
    matrix.rotate(roll, QVector3D(0, 0, 1));
    QVector3D qPosition(position.x, position.y, position.z);
    matrix.translate(-qPosition);
    viewMatrix = matrix;
}

void CameraController::updateProjectionMatrix() {
    projectionMatrix.setToIdentity();
    projectionMatrix.perspective(fov, aspectRatio, nearPlane, farPlane);
}