#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera
{
public:
	Camera(
		const glm::vec3& position = glm::vec3(0.0f, 2.4f, 6.6f),
		const glm::vec3& target = glm::vec3(0.0f, 0.0f, 0.0f),
		const glm::vec3& worldUp = glm::vec3(0.0f, 1.0f, 0.0f)
	);

	// Konfiguracja pozycji, celu i wektora "w gore"
	void setPosition(const glm::vec3& position);
	void setPosition(float x, float y, float z);
	glm::vec3 getPosition() const;

	void setTarget(const glm::vec3& target);
	void setTarget(float x, float y, float z);
	glm::vec3 getTarget() const;

	void setWorldUp(const glm::vec3& worldUp);
	glm::vec3 getWorldUp() const;

	// Konfiguracja wspolrzednych sferycznych (przydatne przy orbicie wokol target)
	void setOrbitAngles(float yawDeg, float pitchDeg);
	void addOrbitAngles(float deltaYawDeg, float deltaPitchDeg);
	float getYaw() const;
	float getPitch() const;

	void setDistance(float distance);
	void addDistance(float deltaDistance, float minDistance = 1.0f, float maxDistance = 30.0f);
	float getDistance() const;

	// Przesuniecie obserwatora (oraz opcjonalnie celu razem z nim)
	void moveBy(const glm::vec3& delta, bool moveTargetToo = false);
	void moveBy(float dx, float dy, float dz, bool moveTargetToo = false);

	// Reset do stanu poczatkowego
	void reset();

	// Macierz widoku i zastosowanie jej w GL_MODELVIEW
	glm::mat4 getViewMatrix() const;
	void applyViewMatrix() const;

private:
	void updatePositionFromOrbit();
	void syncOrbitFromPositionAndTarget();
	static float wrapAngleDeg(float angle);

	glm::vec3 m_position;
	glm::vec3 m_target;
	glm::vec3 m_worldUp;

	glm::vec3 m_initialPosition;
	glm::vec3 m_initialTarget;
	glm::vec3 m_initialWorldUp;

	float m_distance;
	float m_yawDeg;
	float m_pitchDeg;
};