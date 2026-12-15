#pragma once

#include "Primitive.h"

class TriangleStripObject : public Primitive {
public:
    TriangleStripObject();
    TriangleStripObject(
        const std::vector<float>& vertices,
        const std::vector<float>& colors
    );
};