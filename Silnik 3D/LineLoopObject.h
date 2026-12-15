#pragma once

#include "Primitive.h"

class LineLoopObject : public Primitive {
private:
    float lineWidth;

public:
    LineLoopObject(float width = 2.0f);
    LineLoopObject(
        const std::vector<float>& vertices,
        const std::vector<float>& colors,
        float width = 2.0f
    );

    void SetLineWidth(float width);
    float GetLineWidth() const;

    void Draw() const override;
};