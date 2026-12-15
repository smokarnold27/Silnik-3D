#include "LinesObject.h"

LinesObject::LinesObject(float width)
    : Primitive(GL_LINES), lineWidth(width) {
    SetLineWidth(width);
}

LinesObject::LinesObject(
    const std::vector<float>& newVertices,
    const std::vector<float>& newColors,
    float width
)
    : Primitive(GL_LINES), lineWidth(width) {
    SetLineWidth(width);
    SetVertices(newVertices);
    SetColors(newColors);
}

void LinesObject::SetLineWidth(float width) {
    lineWidth = (width > 0.0f) ? width : 1.0f;
}

float LinesObject::GetLineWidth() const {
    return lineWidth;
}

void LinesObject::AddLine(
    float x1, float y1, float z1, float r1, float g1, float b1,
    float x2, float y2, float z2, float r2, float g2, float b2
) {
    AddVertex(x1, y1, z1, r1, g1, b1);
    AddVertex(x2, y2, z2, r2, g2, b2);
}

void LinesObject::Draw() const {
    if (vertices.empty() || colors.empty()) {
        return;
    }

    GLfloat previousWidth = 1.0f;
    glGetFloatv(GL_LINE_WIDTH, &previousWidth);

    glLineWidth(lineWidth);

    Primitive::Draw();

    glLineWidth(previousWidth);
}