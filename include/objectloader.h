#ifndef OBJECTLOADER_H
#define OBJECTLOADER_H

#include <vector>
#include "include/objectdata.h"

class ObjectLoader {
public:
    ObjectLoader();
    ~ObjectLoader() override;

    ObjectData loadPredefinedObject(const std::string& objectType);

private:
};

#endif // OBJECTLOADER_H