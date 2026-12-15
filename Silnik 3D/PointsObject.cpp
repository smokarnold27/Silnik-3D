#include "PointsObject.h"

PointsObject::PointsObject(float size, bool smoothPoints)
    : Primitive(GL_POINTS), pointSize(size), smooth(smoothPoints) {
}

PointsObject::PointsObject(
    const std::vector<float>& newVertices,
    const std::vector<float>& newColors,
    float size,
    bool smoothPoints
)
    : Primitive(GL_POINTS), pointSize(size), smooth(smoothPoints) {
    SetVertices(newVertices);
    SetColors(newColors);
}

void PointsObject::SetPointSize(float size) {
    pointSize = (size > 0.0f) ? size : 1.0f;
}

float PointsObject::GetPointSize() const {
    return pointSize;
}

void PointsObject::SetSmooth(bool enableSmooth) {
    smooth = enableSmooth;
}

bool PointsObject::IsSmooth() const {
    return smooth;
}

void PointsObject::Draw() const {
    if (vertices.empty() || colors.empty()) {
        return;
    }

    GLfloat previousSize = 1.0f;
    glGetFloatv(GL_POINT_SIZE, &previousSize);

    const GLboolean previousSmooth = glIsEnabled(GL_POINT_SMOOTH);

    glPointSize(pointSize);
    if (smooth) {
        glEnable(GL_POINT_SMOOTH);
    }
    else {
        glDisable(GL_POINT_SMOOTH);
    }

    Primitive::Draw();

    if (previousSmooth == GL_TRUE) {
        glEnable(GL_POINT_SMOOTH);
    }
    else {
        glDisable(GL_POINT_SMOOTH);
    }
    glPointSize(previousSize);
}