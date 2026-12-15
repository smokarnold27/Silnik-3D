#include "FreeGlutObjects.h"

void FreeGlutObjects::beginTransform(
	const glm::vec3& position,
	const glm::vec3& rotationDeg,
	const glm::vec3& scale,
	const glm::vec3& color
) {
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();

	glColor3f(color.r, color.g, color.b);
	glTranslatef(position.x, position.y, position.z);

	if (rotationDeg.x != 0.0f) glRotatef(rotationDeg.x, 1.0f, 0.0f, 0.0f);
	if (rotationDeg.y != 0.0f) glRotatef(rotationDeg.y, 0.0f, 1.0f, 0.0f);
	if (rotationDeg.z != 0.0f) glRotatef(rotationDeg.z, 0.0f, 0.0f, 1.0f);

	glScalef(scale.x, scale.y, scale.z);
}

void FreeGlutObjects::endTransform() {
	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();
}

void FreeGlutObjects::drawCube(
	float size,
	const glm::vec3& position,
	const glm::vec3& rotationDeg,
	const glm::vec3& scale,
	const glm::vec3& color,
	bool wireframe
) {
	beginTransform(position, rotationDeg, scale, color);
	if (wireframe) {
		glutWireCube(size);
	}
	else {
		glutSolidCube(size);
	}
	endTransform();
}

void FreeGlutObjects::drawSphere(
	double radius,
	int slices,
	int stacks,
	const glm::vec3& position,
	const glm::vec3& rotationDeg,
	const glm::vec3& scale,
	const glm::vec3& color,
	bool wireframe
) {
	beginTransform(position, rotationDeg, scale, color);
	if (wireframe) {
		glutWireSphere(radius, slices, stacks);
	}
	else {
		glutSolidSphere(radius, slices, stacks);
	}
	endTransform();
}

void FreeGlutObjects::drawCone(
	double base,
	double height,
	int slices,
	int stacks,
	const glm::vec3& position,
	const glm::vec3& rotationDeg,
	const glm::vec3& scale,
	const glm::vec3& color,
	bool wireframe
) {
	beginTransform(position, rotationDeg, scale, color);
	if (wireframe) {
		glutWireCone(base, height, slices, stacks);
	}
	else {
		glutSolidCone(base, height, slices, stacks);
	}
	endTransform();
}

void FreeGlutObjects::drawTorus(
	double innerRadius,
	double outerRadius,
	int sides,
	int rings,
	const glm::vec3& position,
	const glm::vec3& rotationDeg,
	const glm::vec3& scale,
	const glm::vec3& color,
	bool wireframe
) {
	beginTransform(position, rotationDeg, scale, color);
	if (wireframe) {
		glutWireTorus(innerRadius, outerRadius, sides, rings);
	}
	else {
		glutSolidTorus(innerRadius, outerRadius, sides, rings);
	}
	endTransform();
}

void FreeGlutObjects::drawTeapot(
	double size,
	const glm::vec3& position,
	const glm::vec3& rotationDeg,
	const glm::vec3& scale,
	const glm::vec3& color,
	bool wireframe
) {
	beginTransform(position, rotationDeg, scale, color);
	if (wireframe) {
		glutWireTeapot(size);
	}
	else {
		glutSolidTeapot(size);
	}
	endTransform();
}