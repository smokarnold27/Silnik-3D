#pragma once
#include <GL/freeglut.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>

enum class ProjectionType {
	Perspective,
	Orthographic
};

class Engine 
{
public:
	Engine(int width = 800, int height = 600);
	~Engine();

	//Engine(const Engine&) = delete;
	//Engine& operator=(const Engine&) = delete;

	bool init(int argc, char** argv);

	void setFullscreen(bool fullscreen);
	bool isFullscreen() const;

	void setResolution(int width, int height);
	void setProjectionType(ProjectionType type);

private:
	bool initWindowFreeGLUT(int argc, char** argv);
	void applyWindowMode();
	void updateProjection();

	int m_width;
	int m_height;
	bool m_isInitialized;
	bool m_fullscreen;
	ProjectionType m_projectionType;
};