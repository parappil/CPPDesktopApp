#include "include/objectloader.h"

ObjectLoader::ObjectLoader() {}
ObjectLoader::~ObjectLoader() {}

ObjectData ObjectLoader::loadPredefinedObject(const std::string& objectType) {
    // In this simple example, we don't actually load different objects.
    // Returning a default object for demonstration purposes.
    return ObjectData();
}