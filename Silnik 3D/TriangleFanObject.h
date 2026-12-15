#pragma once

#include "Primitive.h"

class TriangleFanObject : public Primitive {
public:
    TriangleFanObject();
    TriangleFanObject(
        const std::vector<float>& vertices,
        const std::vector<float>& colors
    );
};