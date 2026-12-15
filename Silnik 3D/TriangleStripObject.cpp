#include "TriangleStripObject.h"

TriangleStripObject::TriangleStripObject()
    : Primitive(GL_TRIANGLE_STRIP) {
}

TriangleStripObject::TriangleStripObject(
    const std::vector<float>& newVertices,
    const std::vector<float>& newColors
)
    : Primitive(GL_TRIANGLE_STRIP) {
    SetVertices(newVertices);
    SetColors(newColors);
}