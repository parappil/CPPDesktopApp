#ifndef OBJECTDATA_H
#define OBJECTDATA_H

#include <vector>

struct ObjectData {
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
};

#endif // OBJECTDATA_H