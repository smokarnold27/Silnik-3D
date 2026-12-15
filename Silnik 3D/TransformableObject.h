#pragma once

#include <glm/glm.hpp>
#include "GameObject.h"

class TransformableObject : virtual public GameObject {
public:
	virtual ~TransformableObject() = default;

	virtual void translate(const glm::vec3& offset) = 0;
	virtual void rotate(float angleDeg, const glm::vec3& axis) = 0;
	virtual void scale(const glm::vec3& factors) = 0;
};