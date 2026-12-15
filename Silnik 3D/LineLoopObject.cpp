#include "LineLoopObject.h"

LineLoopObject::LineLoopObject(float width)
    : Primitive(GL_LINE_LOOP), lineWidth(width) {
    SetLineWidth(width);
}

LineLoopObject::LineLoopObject(
    const std::vector<float>& newVertices,
    const std::vector<float>& newColors,
    float width
)
    : Primitive(GL_LINE_LOOP), lineWidth(width) {
    SetLineWidth(width);
    SetVertices(newVertices);
    SetColors(newColors);
}

void LineLoopObject::SetLineWidth(float width) {
    lineWidth = (width > 0.0f) ? width : 1.0f;
}

float LineLoopObject::GetLineWidth() const {
    return lineWidth;
}

void LineLoopObject::Draw() const {
    if (vertices.empty() || colors.empty()) {
        return;
    }

    GLfloat previousWidth = 1.0f;
    glGetFloatv(GL_LINE_WIDTH, &previousWidth);

    glLineWidth(lineWidth);

    Primitive::Draw();

    glLineWidth(previousWidth);
}