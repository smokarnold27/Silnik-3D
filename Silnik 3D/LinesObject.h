#pragma once

#include "Primitive.h"

class LinesObject : public Primitive {
private:
    float lineWidth;

public:
    LinesObject(float width = 2.0f);
    LinesObject(
        const std::vector<float>& vertices,
        const std::vector<float>& colors,
        float width = 2.0f
    );

    void SetLineWidth(float width);
    float GetLineWidth() const;

    void AddLine(
        float x1, float y1, float z1, float r1, float g1, float b1,
        float x2, float y2, float z2, float r2, float g2, float b2
    );

    void Draw() const override;
};