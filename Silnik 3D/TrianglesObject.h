#pragma once

#include "Primitive.h"

class TrianglesObject : public Primitive {
public:
    TrianglesObject();
    TrianglesObject(
        const std::vector<float>& vertices,
        const std::vector<float>& colors
    );

    void AddTriangle(
        float x1, float y1, float z1, float r1, float g1, float b1,
        float x2, float y2, float z2, float r2, float g2, float b2,
        float x3, float y3, float z3, float r3, float g3, float b3
    );

    void AddQuad(
        float x1, float y1, float z1, float r1, float g1, float b1,
        float x2, float y2, float z2, float r2, float g2, float b2,
        float x3, float y3, float z3, float r3, float g3, float b3,
        float x4, float y4, float z4, float r4, float g4, float b4
    );
};