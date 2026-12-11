#include "Engine.h"
#include <iostream>

Engine::Engine(int width, int height) : m_width(width), m_height(height), m_isInitialized(false), m_fullscreen(false), m_projectionType(ProjectionType::Perspective) {}

Engine::~Engine() {}

bool Engine::initWindowFreeGLUT(int argc, char** argv) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
	glutInitWindowSize(m_width, m_height);
	glutInitWindowPosition(100, 100);

	int window = glutCreateWindow("3D Engine");
	if (window <= 0) {
		std::cerr << "Failed to create FreeGLUT window." << std::endl;
		return false;
	}
	return true;
}

bool Engine::init(int argc, char** argv) {
	if (m_isInitialized) {
		return true;
	}
	if (!initWindowFreeGLUT(argc, argv)) {
		return false;
	}
	m_isInitialized = true;
	return true;
}

void Engine::applyWindowMode() {
    if (!m_isInitialized) {
        return;
    }

    if (m_fullscreen) {
        glutFullScreen();
    }
    else {
        glutReshapeWindow(m_width, m_height);
        glutPositionWindow(100, 100);
    }
}

void Engine::setFullscreen(bool fullscreen) {
    m_fullscreen = fullscreen;
    applyWindowMode();
}

bool Engine::isFullscreen() const {
    return m_fullscreen;
}

void Engine::setResolution(int width, int height) {
    if (width <= 0 || height <= 0) {
        return;
    }

    m_width = width;
    m_height = height;

    if (m_isInitialized && !m_fullscreen) {
        glutReshapeWindow(m_width, m_height);
    }

    updateProjection();
}

void Engine::updateProjection() {
    if (!m_isInitialized || m_height <= 0) {
        return;
    }

    glViewport(0, 0, m_width, m_height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float aspect = static_cast<float>(m_width) / static_cast<float>(m_height);
    glm::mat4 projection(1.0f);

    if (m_projectionType == ProjectionType::Perspective) {
        projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);
    }
    else {
        float orthoSize = 5.0f;
        projection = glm::ortho(
            -orthoSize * aspect, orthoSize * aspect,
            -orthoSize, orthoSize,
            0.1f, 100.0f
        );
    }

    glLoadMatrixf(glm::value_ptr(projection));
    glMatrixMode(GL_MODELVIEW);
}

void Engine::setProjectionType(ProjectionType type) {
    m_projectionType = type;
    updateProjection();
}