#pragma once

#include "Primitive.h"
#include <glm/glm.hpp>

class LetterA : public Primitive {
private:
    float height;
    float thickness;
    float depth;
    glm::vec3 baseColor;

    void buildGeometry();
    void addBox(
        const glm::vec3& center,
        const glm::vec3& size,
        float rollDegZ
    );

public:
    LetterA(
        float letterHeight = 1.6f,
        float strokeThickness = 0.24f,
        float extrudeDepth = 0.36f,
        const glm::vec3& color = glm::vec3(0.95f, 0.55f, 0.15f)
    );

    float GetHeight() const;
    float GetThickness() const;
    float GetDepth() const;
    const glm::vec3& GetColor() const;
};