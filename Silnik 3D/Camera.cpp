#include "Camera.h"
#include <GL/freeglut.h>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>

Camera::Camera(
	const glm::vec3& position,
	const glm::vec3& target,
	const glm::vec3& worldUp
)
	: m_position(position),
	m_target(target),
	m_worldUp(worldUp),
	m_initialPosition(position),
	m_initialTarget(target),
	m_initialWorldUp(worldUp),
	m_distance(1.0f),
	m_yawDeg(0.0f),
	m_pitchDeg(0.0f) {
	syncOrbitFromPositionAndTarget();
}

void Camera::setPosition(const glm::vec3& position) {
	m_position = position;
	syncOrbitFromPositionAndTarget();
}

void Camera::setPosition(float x, float y, float z) {
	setPosition(glm::vec3(x, y, z));
}

glm::vec3 Camera::getPosition() const {
	return m_position;
}

void Camera::setTarget(const glm::vec3& target) {
	m_target = target;
	syncOrbitFromPositionAndTarget();
}

void Camera::setTarget(float x, float y, float z) {
	setTarget(glm::vec3(x, y, z));
}

glm::vec3 Camera::getTarget() const {
	return m_target;
}

void Camera::setWorldUp(const glm::vec3& worldUp) {
	if (glm::length(worldUp) > 1e-6f) {
		m_worldUp = glm::normalize(worldUp);
	}
}

glm::vec3 Camera::getWorldUp() const {
	return m_worldUp;
}

void Camera::setOrbitAngles(float yawDeg, float pitchDeg) {
	m_yawDeg = wrapAngleDeg(yawDeg);
	m_pitchDeg = wrapAngleDeg(pitchDeg);
	updatePositionFromOrbit();
}

void Camera::addOrbitAngles(float deltaYawDeg, float deltaPitchDeg) {
	m_yawDeg = wrapAngleDeg(m_yawDeg + deltaYawDeg);
	m_pitchDeg = wrapAngleDeg(m_pitchDeg + deltaPitchDeg);
	updatePositionFromOrbit();
}

float Camera::getYaw() const {
	return m_yawDeg;
}

float Camera::getPitch() const {
	return m_pitchDeg;
}

void Camera::setDistance(float distance) {
	m_distance = (distance > 0.05f) ? distance : 0.05f;
	updatePositionFromOrbit();
}

void Camera::addDistance(float deltaDistance, float minDistance, float maxDistance) {
	m_distance += deltaDistance;
	if (m_distance < minDistance) {
		m_distance = minDistance;
	}
	if (m_distance > maxDistance) {
		m_distance = maxDistance;
	}
	updatePositionFromOrbit();
}

float Camera::getDistance() const {
	return m_distance;
}

void Camera::moveBy(const glm::vec3& delta, bool moveTargetToo) {
	m_position += delta;
	if (moveTargetToo) {
		m_target += delta;
	}
	syncOrbitFromPositionAndTarget();
}

void Camera::moveBy(float dx, float dy, float dz, bool moveTargetToo) {
	moveBy(glm::vec3(dx, dy, dz), moveTargetToo);
}

void Camera::reset() {
	m_position = m_initialPosition;
	m_target = m_initialTarget;
	m_worldUp = m_initialWorldUp;
	syncOrbitFromPositionAndTarget();
}

glm::mat4 Camera::getViewMatrix() const {
	const float pitchRad = glm::radians(m_pitchDeg);
	glm::vec3 up = m_worldUp;

	// Zachowanie dotychczasowego zachowania przy przejsciu przez "zenit" (cos(pitch) < 0)
	if (m_worldUp == glm::vec3(0.0f, 1.0f, 0.0f) || m_worldUp == glm::vec3(0.0f, -1.0f, 0.0f)) {
		float signY = (std::cos(pitchRad) >= 0.0f) ? 1.0f : -1.0f;
		up = glm::vec3(0.0f, signY, 0.0f);
	}

	return glm::lookAt(m_position, m_target, up);
}

void Camera::applyViewMatrix() const {
	glm::mat4 view = getViewMatrix();
	glMatrixMode(GL_MODELVIEW);
	glLoadMatrixf(glm::value_ptr(view));
}

void Camera::updatePositionFromOrbit() {
	const float yawRad = glm::radians(m_yawDeg);
	const float pitchRad = glm::radians(m_pitchDeg);

	glm::vec3 offset(
		m_distance * std::cos(pitchRad) * std::sin(yawRad),
		m_distance * std::sin(pitchRad),
		m_distance * std::cos(pitchRad) * std::cos(yawRad)
	);

	m_position = m_target + offset;
}

void Camera::syncOrbitFromPositionAndTarget() {
	glm::vec3 offset = m_position - m_target;
	float len = glm::length(offset);

	if (len <= 1e-6f) {
		m_distance = 0.05f;
		return;
	}

	m_distance = len;
	glm::vec3 dir = offset / len;

	float clampedY = dir.y;
	if (clampedY > 1.0f) clampedY = 1.0f;
	if (clampedY < -1.0f) clampedY = -1.0f;

	float pitchRad = std::asin(clampedY);
	float cosPitch = std::cos(pitchRad);

	m_pitchDeg = wrapAngleDeg(glm::degrees(pitchRad));
	if (std::abs(cosPitch) > 1e-5f) {
		float yawRad = std::atan2(dir.x / cosPitch, dir.z / cosPitch);
		m_yawDeg = wrapAngleDeg(glm::degrees(yawRad));
	}
}

float Camera::wrapAngleDeg(float angle) {
	float wrapped = std::fmod(angle, 360.0f);
	if (wrapped > 180.0f) {
		wrapped -= 360.0f;
	}
	else if (wrapped < -180.0f) {
		wrapped += 360.0f;
	}
	return wrapped;
}