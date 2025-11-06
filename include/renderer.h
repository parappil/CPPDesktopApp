#ifndef RENDERER_H
#define RENDERER_H

#include <QOpenGLFunctions>

class Renderer {
public:
    virtual ~Renderer() = default;
    virtual void initialize(void* windowHandle) = 0;
    virtual void render(void* sceneData, void* cameraData) = 0;
    virtual void setViewportSize(int width, int height) = 0;
};

#endif // RENDERER_H