#include "ShapeObject.h"
#include <GL/freeglut.h>
#include <glm/gtc/type_ptr.hpp>

ShapeObject::ShapeObject(const glm::mat4& modelMatrix)
	: m_modelMatrix(modelMatrix) {
}

void ShapeObject::setModelMatrix(const glm::mat4& modelMatrix) {
	m_modelMatrix = modelMatrix;
}

const glm::mat4& ShapeObject::getModelMatrix() const {
	return m_modelMatrix;
}

void ShapeObject::resetTransform() {
	m_modelMatrix = glm::mat4(1.0f);
}

void ShapeObject::applyModelMatrix() const {
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glMultMatrixf(glm::value_ptr(m_modelMatrix));
}

void ShapeObject::restoreModelMatrix() const {
	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();
}