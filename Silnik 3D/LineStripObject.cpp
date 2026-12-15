#include "LineStripObject.h"

LineStripObject::LineStripObject(float width)
    : Primitive(GL_LINE_STRIP), lineWidth(width) {
    SetLineWidth(width);
}

LineStripObject::LineStripObject(
    const std::vector<float>& newVertices,
    const std::vector<float>& newColors,
    float width
)
    : Primitive(GL_LINE_STRIP), lineWidth(width) {
    SetLineWidth(width);
    SetVertices(newVertices);
    SetColors(newColors);
}

void LineStripObject::SetLineWidth(float width) {
    lineWidth = (width > 0.0f) ? width : 1.0f;
}

float LineStripObject::GetLineWidth() const {
    return lineWidth;
}

void LineStripObject::Draw() const {
    if (vertices.empty() || colors.empty()) {
        return;
    }

    GLfloat previousWidth = 1.0f;
    glGetFloatv(GL_LINE_WIDTH, &previousWidth);

    glLineWidth(lineWidth);

    Primitive::Draw();

    glLineWidth(previousWidth);
}