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