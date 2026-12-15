#include "LetterA.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

LetterA::LetterA(
    float letterHeight,
    float strokeThickness,
    float extrudeDepth,
    const glm::vec3& color
)
    : Primitive(GL_TRIANGLES),
    height((letterHeight > 0.0f) ? letterHeight : 1.6f),
    thickness((strokeThickness > 0.0f) ? strokeThickness : 0.24f),
    depth((extrudeDepth > 0.0f) ? extrudeDepth : 0.36f),
    baseColor(color) {
    buildGeometry();
}

float LetterA::GetHeight() const {
    return height;
}

float LetterA::GetThickness() const {
    return thickness;
}

float LetterA::GetDepth() const {
    return depth;
}

const glm::vec3& LetterA::GetColor() const {
    return baseColor;
}

void LetterA::addBox(
    const glm::vec3& center,
    const glm::vec3& size,
    float rollDegZ
) {
    const float hx = size.x * 0.5f;
    const float hy = size.y * 0.5f;
    const float hz = size.z * 0.5f;

    // 8 lokalnych naroznikow prostopadloscianu
    const glm::vec3 localCorners[8] = {
        { -hx, -hy,  hz }, // 0: lewy-dol-przod
        { hx, -hy,  hz }, // 1: prawy-dol-przod
        { hx,  hy,  hz }, // 2: prawy-gora-przod
        { -hx,  hy,  hz }, // 3: lewy-gora-przod
        { -hx, -hy, -hz }, // 4: lewy-dol-tyl
        { hx, -hy, -hz }, // 5: prawy-dol-tyl
        { hx,  hy, -hz }, // 6: prawy-gora-tyl
        { -hx,  hy, -hz }  // 7: lewy-gora-tyl
    };

    glm::mat4 model(1.0f);
    model = glm::translate(model, center);
    if (rollDegZ != 0.0f) {
        model = glm::rotate(model, glm::radians(rollDegZ), glm::vec3(0.0f, 0.0f, 1.0f));
    }

    glm::vec3 worldCorners[8];
    for (int i = 0; i < 8; ++i) {
        worldCorners[i] = glm::vec3(model * glm::vec4(localCorners[i], 1.0f));
    }

    // 6 scian (kazda jako 2 trojkaty CCW na zewnatrz)
    static const int faceQuads[6][4] = {
        { 0, 1, 2, 3 }, // przod (+Z)
        { 5, 4, 7, 6 }, // tyl (-Z)
        { 4, 0, 3, 7 }, // lewa (-X)
        { 1, 5, 6, 2 }, // prawa (+X)
        { 3, 2, 6, 7 }, // gora (+Y)
        { 4, 5, 1, 0 }  // dol (-Y)
    };

    for (int f = 0; f < 6; ++f) {
        const glm::vec3& p0 = worldCorners[faceQuads[f][0]];
        const glm::vec3& p1 = worldCorners[faceQuads[f][1]];
        const glm::vec3& p2 = worldCorners[faceQuads[f][2]];
        const glm::vec3& p3 = worldCorners[faceQuads[f][3]];

        // Normalna obliczona iloczynem wektorowym (p1 - p0) x (p2 - p0)
        glm::vec3 n = glm::cross(p1 - p0, p2 - p0);
        const float len = glm::length(n);
        if (len > 1e-6f) {
            n /= len;
        }

        const glm::vec3 quadVerts[4] = { p0, p1, p2, p3 };
        const unsigned int vStart = static_cast<unsigned int>(GetVertexCount());

        for (int k = 0; k < 4; ++k) {
            AddVertex(
                quadVerts[k].x, quadVerts[k].y, quadVerts[k].z,
                baseColor.r, baseColor.g, baseColor.b
            );
            AddNormal(n.x, n.y, n.z);
        }

        // Trojkat 1: 0 -> 1 -> 2
        AddIndex(vStart + 0);
        AddIndex(vStart + 1);
        AddIndex(vStart + 2);

        // Trojkat 2: 0 -> 2 -> 3
        AddIndex(vStart + 0);
        AddIndex(vStart + 2);
        AddIndex(vStart + 3);
    }
}

void LetterA::buildGeometry() {
    Clear();

    // Szerszy rozstaw ramion (15 stopni od pionu)
    const float legAngleDeg = 15.0f;
    const float legAngleRad = glm::radians(legAngleDeg);

    // Wysokosc srodka gornej poziomej belki tak, aby gorny brzeg literki wypadal na `height`
    const float topBarHeight = thickness * 0.85f;
    const float topBarY = height - topBarHeight * 0.45f;

    // Pol-rozstaw ramion na wysokosci gornej belki oraz na dole (y = 0)
    const float topHalfSpanX = thickness * 0.65f;
    const float bottomHalfSpanX = topHalfSpanX + topBarY * std::tan(legAngleRad);

    // Dlugosc kazdego ramienia miedzy podstawa (y = 0) a gorny poziomem belki
    const float legLength = topBarY / std::cos(legAngleRad);

    // Lewe ramie
    addBox(
        glm::vec3(-(bottomHalfSpanX + topHalfSpanX) * 0.5f, topBarY * 0.5f, 0.0f),
        glm::vec3(thickness, legLength, depth),
        -legAngleDeg
    );

    // Prawe ramie
    addBox(
        glm::vec3((bottomHalfSpanX + topHalfSpanX) * 0.5f, topBarY * 0.5f, 0.0f),
        glm::vec3(thickness, legLength, depth),
        legAngleDeg
    );

    // Krotka pozioma belka na gorze wyrownujaca wierzcholek literki
    const float topBarWidth = topHalfSpanX * 2.0f + thickness * 0.8f;
    addBox(
        glm::vec3(0.0f, topBarY, 0.0f),
        glm::vec3(topBarWidth, topBarHeight, depth),
        0.0f
    );

    // Srodkowa poprzeczka (ok. 36% wysokosci litery)
    const float crossBarY = height * 0.36f;
    const float spanAtCrossBar = topHalfSpanX + (topBarY - crossBarY) * std::tan(legAngleRad);
    const float crossBarWidth = spanAtCrossBar * 2.0f + thickness * 0.5f;

    addBox(
        glm::vec3(0.0f, crossBarY, 0.0f),
        glm::vec3(crossBarWidth, thickness * 0.75f, depth * 0.92f),
        0.0f
    );
}