#ifndef VECTOR3_H
#define VECTOR3_H

struct Vector3 {
    float x, y, z;
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
};

#endif // VECTOR3_H