#include "Primitive.h"

Primitive::Primitive(GLenum drawMode)
    : mode(drawMode) {
}

void Primitive::SetVertices(const std::vector<float>& newVertices) {
    vertices = newVertices;
}

void Primitive::SetNormals(const std::vector<float>& newNormals) {
    normals = newNormals;
}

void Primitive::SetColors(const std::vector<float>& newColors) {
    colors = newColors;
}

void Primitive::SetIndices(const std::vector<unsigned int>& newIndices) {
    indices = newIndices;
}

void Primitive::AddVertex(float x, float y, float z, float r, float g, float b) {
    vertices.push_back(x);
    vertices.push_back(y);
    vertices.push_back(z);

    colors.push_back(r);
    colors.push_back(g);
    colors.push_back(b);
}

void Primitive::AddNormal(float nx, float ny, float nz) {
    normals.push_back(nx);
    normals.push_back(ny);
    normals.push_back(nz);
}

void Primitive::AddIndex(unsigned int index) {
    indices.push_back(index);
}

void Primitive::Clear() {
    vertices.clear();
    normals.clear();
    colors.clear();
    indices.clear();
}

GLenum Primitive::GetMode() const {
    return mode;
}

size_t Primitive::GetVertexCount() const {
    return vertices.size() / 3;
}

bool Primitive::HasIndices() const {
    return !indices.empty();
}

void Primitive::Draw() const {
    if (vertices.empty() || colors.empty()) {
        return;
    }

    const GLsizei vertexCount = static_cast<GLsizei>(vertices.size() / 3);
    const size_t colorCount = colors.size() / 3;
    const size_t normalCount = normals.size() / 3;

    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, vertices.data());

    const bool useNormals = (normalCount == static_cast<size_t>(vertexCount));
    if (useNormals) {
        glEnableClientState(GL_NORMAL_ARRAY);
        glNormalPointer(GL_FLOAT, 0, normals.data());
    }

    const bool useColors = (colorCount == static_cast<size_t>(vertexCount));
    if (useColors) {
        glEnableClientState(GL_COLOR_ARRAY);
        glColorPointer(3, GL_FLOAT, 0, colors.data());
    }

    if (!indices.empty()) {
        glDrawElements(
            mode,
            static_cast<GLsizei>(indices.size()),
            GL_UNSIGNED_INT,
            indices.data()
        );
    }
    else {
        glDrawArrays(mode, 0, vertexCount);
    }

    if (useColors) {
        glDisableClientState(GL_COLOR_ARRAY);
    }
    if (useNormals) {
        glDisableClientState(GL_NORMAL_ARRAY);
    }
    glDisableClientState(GL_VERTEX_ARRAY);
}