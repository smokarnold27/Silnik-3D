#pragma once

#include <glm/glm.hpp>
#include "DrawableObject.h"
#include "TransformableObject.h"

class ShapeObject : virtual public DrawableObject, virtual public TransformableObject {
public:
	virtual ~ShapeObject() = default;

	void setModelMatrix(const glm::mat4& modelMatrix);
	const glm::mat4& getModelMatrix() const;
	void resetTransform();

	void applyModelMatrix() const;
	void restoreModelMatrix() const;

protected:
	ShapeObject(const glm::mat4& modelMatrix = glm::mat4(1.0f));

	glm::mat4 m_modelMatrix;
};