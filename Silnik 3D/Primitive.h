#pragma once

#include <vector>
#include <GL/freeglut.h>

class Primitive {
protected:
    GLenum mode;
    std::vector<float> vertices;
    std::vector<float> normals;
    std::vector<float> colors;
    std::vector<unsigned int> indices;

    Primitive(GLenum drawMode);

public:
    virtual ~Primitive() = default;

    void SetVertices(const std::vector<float>& newVertices);
    void SetNormals(const std::vector<float>& newNormals);
    void SetColors(const std::vector<float>& newColors);
    void SetIndices(const std::vector<unsigned int>& newIndices);

    void AddVertex(float x, float y, float z, float r, float g, float b);
    void AddNormal(float nx, float ny, float nz);
    void AddIndex(unsigned int index);
    void Clear();

    GLenum GetMode() const;
    size_t GetVertexCount() const;
    bool HasIndices() const;

    virtual void Draw() const;
};