#include "Engine.h"
#include "FreeGlutObjects.h"
#include "PointsObject.h"
#include "LinesObject.h"
#include "LineStripObject.h"
#include "LineLoopObject.h"
#include "TrianglesObject.h"
#include "TriangleStripObject.h"
#include "TriangleFanObject.h"
#include "IndexedCube.h"
#include "LetterA.h"
#include <iostream>
#include <cmath>

Engine* Engine::s_instance = nullptr;

// Konstruktor i destruktor
// Tworzy i niszczy instancje silnika, dbajac o wywolanie deinicjacji
// oraz wyczyszczenie statycznego wskaznika s_instance.

Engine::Engine(int width, int height)
	: m_windowId(0),
	m_width(width),
	m_height(height),
	m_windowWidth(width),
	m_windowHeight(height),
	m_isInitialized(false),
	m_fullscreen(false),
	m_projectionType(ProjectionType::Perspective),
	m_doubleBuffer(true),
	m_depthTestEnabled(true),
	m_clearColor(0.12f, 0.14f, 0.18f, 1.0f),
	m_targetFps(60),
	m_lastTimeMs(0),
	m_deltaTime(0.0f),
	m_camera(glm::vec3(0.0f, 0.0f, 7.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f)),
	m_lastMouseX(0),
	m_lastMouseY(0),
	m_mouseDragging(false) {
	m_camera.setOrbitAngles(0.0f, 20.0f);
	s_instance = this;
}

Engine::~Engine() {
	shutdown();
	if (s_instance == this) {
		s_instance = nullptr;
	}
}

// Cykl zycia silnika (inicjalizacja, uruchomienie i zamkniecie)
// Przygotowuje okno oraz stan OpenGL w init(), uruchamia petle glowna
// w run() oraz zwalnia okno i zasoby biblioteki w shutdown().

bool Engine::init(int argc, char** argv) {
	if (m_isInitialized) {
		return true;
	}
	if (!initWindowFreeGLUT(argc, argv)) {
		return false;
	}

	m_isInitialized = true;
	setClearColor(m_clearColor);
	setDepthTestEnabled(m_depthTestEnabled);
	updateProjection();

	if (m_fullscreen) {
		applyWindowMode();
	}
	else {
		glutPostRedisplay();
	}

	return true;
}

void Engine::run() {
	if (!m_isInitialized) {
		std::cerr << "Engine is not initialized. Call init() before run()." << std::endl;
		return;
	}

	glutDisplayFunc(Engine::displayCallback);
	glutReshapeFunc(Engine::reshapeCallback);
	registerInputCallbacks();

	m_lastTimeMs = glutGet(GLUT_ELAPSED_TIME);
	m_deltaTime = 0.0f;

	unsigned int intervalMs = (m_targetFps > 0) ? static_cast<unsigned int>(1000 / m_targetFps) : 16;
	glutTimerFunc(intervalMs, Engine::timerCallback, 0);
	glutMainLoop();

	shutdown();
}

void Engine::shutdown() {
	if (!m_isInitialized) {
		return;
	}

	m_isInitialized = false;
	unregisterInputCallbacks();

	if (m_windowId > 0) {
		glutDestroyWindow(m_windowId);
		m_windowId = 0;
	}
}

// Okno i tryb wyswietlania
// Zarzadza rozmiarami okna oraz trybem pelnoekranowym, a takze
// obsluguje inicjalizacje okna FreeGLUT i reakcje na zmiane jego wymiarow.

void Engine::setFullscreen(bool fullscreen) {
	m_fullscreen = fullscreen;
	applyWindowMode();
}

void Engine::setResolution(int width, int height) {
	if (width <= 0 || height <= 0) {
		return;
	}

	m_width = width;
	m_height = height;
	m_windowWidth = width;
	m_windowHeight = height;

	if (m_isInitialized && !m_fullscreen) {
		glutReshapeWindow(m_windowWidth, m_windowHeight);
	}
	else {
		updateProjection();
	}
}

bool Engine::initWindowFreeGLUT(int argc, char** argv) {
	glutInit(&argc, argv);
	glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

	unsigned int displayMode = GLUT_RGBA;
	displayMode |= (m_doubleBuffer ? GLUT_DOUBLE : GLUT_SINGLE);
	if (m_depthTestEnabled) {
		displayMode |= GLUT_DEPTH;
	}

	glutInitDisplayMode(displayMode);
	glutInitWindowSize(m_width, m_height);
	glutInitWindowPosition(100, 100);

	m_windowId = glutCreateWindow("3D Engine");
	if (m_windowId <= 0) {
		std::cerr << "Failed to create FreeGLUT window." << std::endl;
		return false;
	}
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
		glutPositionWindow(100, 100);
		glutReshapeWindow(m_windowWidth, m_windowHeight);
		glutPostRedisplay();
	}
}

void Engine::handleReshape(int width, int height) {
	if (width <= 0 || height <= 0) {
		return;
	}

	m_width = width;
	m_height = height;
	if (!m_fullscreen) {
		m_windowWidth = width;
		m_windowHeight = height;
	}
	updateProjection();
}

// Rzutowanie i macierz widoku
// Przelicza macierz rzutowania oraz dopasowuje viewport do aktualnych
// wymiarow okna, a takze wyznacza macierz widoku kamery (glm::lookAt).

void Engine::setProjectionType(ProjectionType type) {
	m_projectionType = type;
	updateProjection();
}

void Engine::toggleProjectionType() {
	setProjectionType(
		m_projectionType == ProjectionType::Perspective
		? ProjectionType::Orthographic
		: ProjectionType::Perspective
	);
}

ProjectionType Engine::getProjectionType() const {
	return m_projectionType;
}

void Engine::setDoubleBuffer(bool enabled) {
	m_doubleBuffer = enabled;
}

void Engine::setDepthTestEnabled(bool enabled) {
	m_depthTestEnabled = enabled;
	if (!m_isInitialized) {
		return;
	}

	if (m_depthTestEnabled) {
		glEnable(GL_DEPTH_TEST);
	}
	else {
		glDisable(GL_DEPTH_TEST);
	}
}

void Engine::setClearColor(const glm::vec4& color) {
	m_clearColor = color;
	if (m_isInitialized) {
		glClearColor(m_clearColor.r, m_clearColor.g, m_clearColor.b, m_clearColor.a);
	}
}

void Engine::setClearColor(float r, float g, float b, float a) {
	setClearColor(glm::vec4(r, g, b, a));
}

Camera& Engine::getCamera() {
	return m_camera;
}

const Camera& Engine::getCamera() const {
	return m_camera;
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

void Engine::applyViewMatrix() {
	m_camera.applyViewMatrix();
}

void Engine::resetCamera() {
	m_camera.reset();
	m_mouseDragging = false;
}

// Czas i tempo pracy
// Przechowuje docelowa liczbe klatek na sekunde (FPS), na podstawie ktorej
// sterowany jest odstep czasowy pomiedzy kolejnymi krokami timera.

void Engine::setTargetFps(int fps) {
	if (fps > 0) {
		m_targetFps = fps;
	}
}

// Obsluga wejscia (klawiatura i mysz)
// Rejestruje funkcje odbierajace zdarzenia klawiatury i myszy z FreeGLUT
// oraz reaguje na klawisze sterujace, strzalki i przeciaganie kursorem.

void Engine::registerInputCallbacks() {
	glutKeyboardFunc(Engine::keyboardCallback);
	glutSpecialFunc(Engine::specialCallback);
	glutMouseFunc(Engine::mouseCallback);
	glutMotionFunc(Engine::motionCallback);
	glutMouseWheelFunc(Engine::mouseWheelCallback);
}

void Engine::unregisterInputCallbacks() {
	glutDisplayFunc(nullptr);
	glutReshapeFunc(nullptr);
	glutKeyboardFunc(nullptr);
	glutSpecialFunc(nullptr);
	glutMouseFunc(nullptr);
	glutMotionFunc(nullptr);
	glutMouseWheelFunc(nullptr);
}

void Engine::handleKeyDown(unsigned char key, int x, int y) {
	(void)x;
	(void)y;

	switch (key) {
	case 27: // ESC
		glutLeaveMainLoop();
		break;
	case 'f':
	case 'F':
		setFullscreen(!m_fullscreen);
		break;
	case 'p':
	case 'P':
		toggleProjectionType();
		break;
	case 'r':
	case 'R':
		resetCamera();
		break;
	default:
		break;
	}
}

void Engine::handleSpecialKey(int key, int x, int y) {
	(void)x;
	(void)y;

	const float turnSpeedDegPerSec = 90.0f;
	const float dt = (m_deltaTime > 0.0f) ? m_deltaTime : (1.0f / 60.0f);
	const float step = turnSpeedDegPerSec * dt;

	switch (key) {
	case GLUT_KEY_LEFT:
		m_camera.addOrbitAngles(-step, 0.0f);
		break;
	case GLUT_KEY_RIGHT:
		m_camera.addOrbitAngles(step, 0.0f);
		break;
	case GLUT_KEY_UP:
		m_camera.addOrbitAngles(0.0f, step);
		break;
	case GLUT_KEY_DOWN:
		m_camera.addOrbitAngles(0.0f, -step);
		break;
	default:
		break;
	}
}

void Engine::handleMouseClick(int button, int state, int x, int y) {
	if (button == GLUT_LEFT_BUTTON) {
		if (state == GLUT_DOWN) {
			m_mouseDragging = true;
			m_lastMouseX = x;
			m_lastMouseY = y;
		}
		else if (state == GLUT_UP) {
			m_mouseDragging = false;
		}
	}
}

void Engine::handleMouseMove(int x, int y) {
	if (!m_mouseDragging) {
		return;
	}

	int dx = x - m_lastMouseX;
	int dy = y - m_lastMouseY;
	m_lastMouseX = x;
	m_lastMouseY = y;

	const float sensitivity = 0.4f;
	m_camera.addOrbitAngles(-static_cast<float>(dx) * sensitivity, static_cast<float>(dy) * sensitivity);
}

void Engine::handleMouseWheel(int wheel, int direction, int x, int y) {
	(void)wheel;
	(void)x;
	(void)y;

	if (direction == 0) {
		return;
	}

	const float zoomStep = 0.5f;
	const float minDistance = 1.0f;
	const float maxDistance = 30.0f;

	if (direction > 0) {
		m_camera.addDistance(-zoomStep, minDistance, maxDistance);
	}
	else {
		m_camera.addDistance(zoomStep, minDistance, maxDistance);
	}
}

// Petla glowna i rysowanie klatki
// Aktualizuje czas deltaTime, planuje kolejne wywolanie czasomierza i zleca
// przerysowanie okna, a w renderFrame() czysci bufory i ustawia widok.

void Engine::updateTimer() {
	if (!m_isInitialized) {
		return;
	}

	int nowMs = glutGet(GLUT_ELAPSED_TIME);
	int elapsedMs = nowMs - m_lastTimeMs;
	if (elapsedMs < 0) {
		elapsedMs = 0;
	}

	m_lastTimeMs = nowMs;
	m_deltaTime = static_cast<float>(elapsedMs) / 1000.0f;

	unsigned int intervalMs = (m_targetFps > 0) ? static_cast<unsigned int>(1000 / m_targetFps) : 16;
	if (intervalMs == 0) {
		intervalMs = 1;
	}
	glutTimerFunc(intervalMs, Engine::timerCallback, 0);
	glutPostRedisplay();
}

void Engine::renderFrame() {
	if (!m_isInitialized) {
		return;
	}

	GLbitfield clearMask = GL_COLOR_BUFFER_BIT;
	if (m_depthTestEnabled) {
		clearMask |= GL_DEPTH_BUFFER_BIT;
	}

	glClear(clearMask);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	applyViewMatrix();

	FreeGlutObjects::drawTeapot(
		0.7,
		glm::vec3(0.0f, 0.0f, 0.0f),
		glm::vec3(0.0f, 0.0f, 0.0f),
		glm::vec3(1.0f),
		glm::vec3(0.9f, 0.75f, 0.3f)
	);

	FreeGlutObjects::drawSphere(
		0.65,
		20,
		20,
		glm::vec3(2.0f, 0.0f, 0.0f),
		glm::vec3(0.0f),
		glm::vec3(1.0f),
		glm::vec3(0.35f, 0.7f, 1.0f)
	);

	// Testowy obiekt PointsObject (GL_POINTS) - najwyzszy rzad
	PointsObject testPoints(8.0f, false);
	testPoints.SetVertices({
		-2.2f,  2.4f, 0.0f,
		-0.7f,  2.4f, 0.0f,
		 0.7f,  2.4f, 0.0f,
		 2.2f,  2.4f, 0.0f
		});
	testPoints.SetColors({
		1.0f, 0.0f, 0.0f,   // czerwony
		0.0f, 1.0f, 0.0f,   // zielony
		0.0f, 0.0f, 1.0f,   // niebieski
		1.0f, 1.0f, 0.0f    // zolty
		});
	testPoints.Draw();

	// Testowy obiekt LineStripObject (GL_LINE_STRIP - lamana otwarta)
	LineStripObject testLineStrip(3.0f);
	testLineStrip.SetVertices({
		-2.4f,  1.9f, 0.0f,
		-1.2f,  2.15f, 0.0f,
		 0.0f,  1.85f, 0.0f,
		 1.2f,  2.15f, 0.0f,
		 2.4f,  1.95f, 0.0f
		});
	testLineStrip.SetColors({
		1.0f, 0.3f, 0.3f,
		1.0f, 0.9f, 0.2f,
		0.3f, 1.0f, 0.6f,
		0.3f, 0.7f, 1.0f,
		1.0f, 0.4f, 0.8f
		});
	testLineStrip.Draw();

	// Testowy obiekt LinesObject (GL_LINES - niezalezne odcinki) - po lewej stronie
	LinesObject testLines(3.0f);
	testLines.SetVertices({
		-2.6f,  1.15f, 0.0f,  // odcinek 1: poczatek
		-1.5f,  1.15f, 0.0f,  // odcinek 1: koniec
		-2.6f,  1.50f, 0.0f,  // odcinek 2: poczatek
		-1.5f,  1.65f, 0.0f   // odcinek 2: koniec
		});
	testLines.SetColors({
		1.0f, 0.2f, 0.2f,
		1.0f, 0.8f, 0.2f,
		0.2f, 1.0f, 0.4f,
		0.2f, 0.7f, 1.0f
		});
	testLines.Draw();

	// Testowy obiekt LineLoopObject (GL_LINE_LOOP - lamana zamknieta) - na srodku nad czajnikiem
	LineLoopObject testLineLoop(3.0f);
	testLineLoop.SetVertices({
		-0.7f,  1.10f, 0.0f,
		 0.7f,  1.10f, 0.0f,
		 0.7f,  1.65f, 0.0f,
		-0.7f,  1.65f, 0.0f
		});
	testLineLoop.SetColors({
		1.0f, 0.2f, 0.2f,
		0.2f, 1.0f, 0.2f,
		0.2f, 0.6f, 1.0f,
		1.0f, 1.0f, 0.2f
		});
	testLineLoop.Draw();

	// Testowy obiekt TrianglesObject (GL_TRIANGLES) - po lewej na dole
	TrianglesObject testTriangles;

	// Pojedynczy trojkat
	testTriangles.AddTriangle(
		-2.6f, -2.15f, 0.0f, 1.0f, 0.2f, 0.2f,
		-1.85f, -2.15f, 0.0f, 0.2f, 1.0f, 0.2f,
		-2.225f, -1.35f, 0.0f, 0.2f, 0.6f, 1.0f
	);

	// Czworokat zlozony z dwoch trojkatow (CCW)
	testTriangles.AddQuad(
		-1.60f, -2.15f, 0.0f, 1.0f, 0.8f, 0.2f,
		-0.75f, -2.15f, 0.0f, 1.0f, 0.4f, 0.2f,
		-0.75f, -1.35f, 0.0f, 0.3f, 0.8f, 1.0f,
		-1.60f, -1.35f, 0.0f, 0.4f, 1.0f, 0.5f
	);
	testTriangles.Draw();

	// Testowy obiekt TriangleStripObject (GL_TRIANGLE_STRIP) - na srodku na dole
	TriangleStripObject testStrip;
	testStrip.SetVertices({
		-0.50f, -2.15f, 0.0f,
		-0.50f, -1.35f, 0.0f,
		 0.05f, -2.15f, 0.0f,
		 0.05f, -1.35f, 0.0f,
		 0.60f, -2.15f, 0.0f,
		 0.60f, -1.35f, 0.0f
		});
	testStrip.SetColors({
		1.0f, 0.2f, 0.2f,
		1.0f, 0.7f, 0.2f,
		0.2f, 1.0f, 0.3f,
		0.2f, 0.8f, 1.0f,
		0.7f, 0.3f, 1.0f,
		1.0f, 0.3f, 0.8f
		});
	testStrip.Draw();

	// Testowy obiekt TriangleFanObject (GL_TRIANGLE_FAN) - po prawej na dole
	TriangleFanObject testFan;
	testFan.SetVertices({
		 1.75f, -1.75f, 0.0f,  // centrum wachlarza (v0)
		 1.15f, -2.10f, 0.0f,  // v1
		 1.75f, -2.25f, 0.0f,  // v2
		 2.35f, -2.10f, 0.0f,  // v3
		 2.45f, -1.55f, 0.0f,  // v4
		 1.75f, -1.25f, 0.0f,  // v5
		 1.05f, -1.55f, 0.0f   // v6
		});
	testFan.SetColors({
		1.0f, 1.0f, 0.4f,   // jasne centrum
		1.0f, 0.2f, 0.2f,
		1.0f, 0.6f, 0.2f,
		0.2f, 1.0f, 0.4f,
		0.2f, 0.8f, 1.0f,
		0.6f, 0.4f, 1.0f,
		1.0f, 0.3f, 0.7f
		});
	testFan.Draw();

	// Testowy obiekt IndexedCube (ustawiony na prosto w miejscu (-2.0, 0.0, 0.0))
	IndexedCube testCube(1.0f);
	testCube.translate(glm::vec3(-2.0f, 0.0f, 0.0f));
	testCube.draw();

	// Testowy obiekt zlozony LetterA (litera "A" zbudowana z trojkatow)
	glPushMatrix();
	glm::mat4 letterModel(1.0f);
	letterModel = glm::translate(letterModel, glm::vec3(1.55f, 1.08f, 0.0f));
	letterModel = glm::scale(letterModel, glm::vec3(0.42f));
	glMultMatrixf(glm::value_ptr(letterModel));

	LetterA testLetterA;
	testLetterA.Draw();
	glPopMatrix();

	if (m_doubleBuffer) {
		glutSwapBuffers();
	}
	else {
		glFlush();
	}
}

// Statyczne funkcje zwrotne (callbacki FreeGLUT)
// Posrednicza miedzy interfejsem FreeGLUT a metodami obiektu Engine
// za pomoca statycznego wskaznika s_instance.

void Engine::displayCallback() {
	if (s_instance) {
		s_instance->renderFrame();
	}
}

void Engine::reshapeCallback(int width, int height) {
	if (s_instance) {
		s_instance->handleReshape(width, height);
	}
}

void Engine::timerCallback(int value) {
	(void)value;
	if (s_instance) {
		s_instance->updateTimer();
	}
}

void Engine::keyboardCallback(unsigned char key, int x, int y) {
	if (s_instance) {
		s_instance->handleKeyDown(key, x, y);
	}
}

void Engine::specialCallback(int key, int x, int y) {
	if (s_instance) {
		s_instance->handleSpecialKey(key, x, y);
	}
}

void Engine::mouseCallback(int button, int state, int x, int y) {
	if (s_instance) {
		s_instance->handleMouseClick(button, state, x, y);
	}
}

void Engine::motionCallback(int x, int y) {
	if (s_instance) {
		s_instance->handleMouseMove(x, y);
	}
}

void Engine::mouseWheelCallback(int wheel, int direction, int x, int y) {
	if (s_instance) {
		s_instance->handleMouseWheel(wheel, direction, x, y);
	}
}