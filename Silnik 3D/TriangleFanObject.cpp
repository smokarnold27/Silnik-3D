#include "TriangleFanObject.h"

TriangleFanObject::TriangleFanObject()
    : Primitive(GL_TRIANGLE_FAN) {
}

TriangleFanObject::TriangleFanObject(
    const std::vector<float>& newVertices,
    const std::vector<float>& newColors
)
    : Primitive(GL_TRIANGLE_FAN) {
    SetVertices(newVertices);
    SetColors(newColors);
}