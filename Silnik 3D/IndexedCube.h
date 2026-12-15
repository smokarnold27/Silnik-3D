#pragma once

#include <glm/gtc/matrix_transform.hpp>
#include "Primitive.h"
#include "ShapeObject.h"

class IndexedCube : public Primitive, public ShapeObject {
private:
	float size;

	void buildGeometry(float cubeSize);

public:
	IndexedCube(float cubeSize = 1.0f);

	float GetSize() const;

	void translate(const glm::vec3& offset) override;
	void rotate(float angleDeg, const glm::vec3& axis) override;
	void scale(const glm::vec3& factors) override;
	void draw() const override;
};