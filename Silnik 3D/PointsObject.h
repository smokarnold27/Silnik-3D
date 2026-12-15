#pragma once

#include "Primitive.h"

class PointsObject : public Primitive {
private:
    float pointSize;
    bool smooth;

public:
    PointsObject(float size = 4.0f, bool smoothPoints = false);
    PointsObject(
        const std::vector<float>& vertices,
        const std::vector<float>& colors,
        float size = 4.0f,
        bool smoothPoints = false
    );

    void SetPointSize(float size);
    float GetPointSize() const;

    void SetSmooth(bool enableSmooth);
    bool IsSmooth() const;

    void Draw() const override;
};