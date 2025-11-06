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