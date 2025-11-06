#ifndef CAMERACONTROLLER_H
#define CAMERACONTROLLER_H

#include <QMatrix4x4>
#include "include/math/vector3.h"

class CameraController {
public:
    CameraController();
    ~CameraController() override;

    QMatrix4x4 getViewMatrix();
    QMatrix4x4 getProjectionMatrix();

    void setPosition(const Vector3& position);
    void setRotation(float pitch, float yaw, float roll);
    void setAspectRatio(float ratio);

private:
    Vector3 position;
    float pitch;
    float yaw;
    float roll;
    float aspectRatio;
    float fov;
    float nearPlane;
    float farPlane;

    void updateViewMatrix();
    void updateProjectionMatrix();
};

#endif // CAMERACONTROLLER_H