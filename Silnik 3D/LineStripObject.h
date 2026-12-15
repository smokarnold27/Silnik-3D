#pragma once

#include "Primitive.h"

class LineStripObject : public Primitive {
private:
    float lineWidth;

public:
    LineStripObject(float width = 2.0f);
    LineStripObject(
        const std::vector<float>& vertices,
        const std::vector<float>& colors,
        float width = 2.0f
    );

    void SetLineWidth(float width);
    float GetLineWidth() const;

    void Draw() const override;
};