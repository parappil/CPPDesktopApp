#ifndef OBJECTVIEWER_OBJECTDATA_H
#define OBJECTVIEWER_OBJECTDATA_H

#include <vector>
#include <QOpenGLFunctions>
#include <glm/glm.hpp>

class ObjectData : protected QOpenGLFunctions {
public:
    ObjectData(const std::vector<float>& vertices, const std::vector<unsigned int>& indices, const std::vector<float>& normals);
    ~ObjectData() override;

    const std::vector<float>& getVertices() const;
    const std::vector<unsigned int>& getIndices() const;
    const std::vector<float>& getNormals() const;

    // Material properties
    struct Material {
        glm::vec3 ambient;
        glm::vec3 diffuse;
        glm::vec3 specular;
        float shininess;
    };
    Material material;

    GLuint vao; // Vertex Array Object
    GLuint vbo; // Vertex Buffer Object
    GLuint ebo; // Element Buffer Object
    GLuint nbo; // Normal Buffer Object

    void setupMesh();

private:
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    std::vector<float> normals;
};

#endif //OBJECTVIEWER_OBJECTDATA_H