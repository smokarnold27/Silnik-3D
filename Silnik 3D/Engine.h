#pragma once
#include "Camera.h"
#include <GL/freeglut.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

enum class ProjectionType {
	Perspective,
	Orthographic
};

class Engine
{
public:
	// Konstruktor i destruktor
	// Tworzy i niszczy instancje silnika, dbajac o wywolanie deinicjacji
	// oraz wyczyszczenie statycznego wskaznika s_instance.
	Engine(int width = 800, int height = 600);
	~Engine();

	Engine(const Engine&) = delete;
	Engine& operator=(const Engine&) = delete;

	// Cykl zycia silnika (inicjalizacja, uruchomienie i zamkniecie)
	// Przygotowuje okno oraz stan OpenGL w init(), uruchamia petle glowna
	// w run() oraz zwalnia okno i zasoby biblioteki w shutdown().
	bool init(int argc, char** argv);
	void run();
	void shutdown();

	// Okno i tryb wyswietlania
	// Zarzadza rozmiarami okna oraz trybem pelnoekranowym, a takze
	// umozliwia dynamiczna zmiane rozdzielczosci w trakcie pracy programu.
	void setFullscreen(bool fullscreen);
	void setResolution(int width, int height);

	// Rzutowanie, buforowanie i kolor tla
	// Konfiguruje rzutowanie perspektywiczne lub prostokatne, tryb buforowania,
	// test glebokosci (bufor Z) oraz kolor czyszczenia ekranu.
	void setProjectionType(ProjectionType type);
	void toggleProjectionType();
	ProjectionType getProjectionType() const;
	void setDoubleBuffer(bool enabled);
	void setDepthTestEnabled(bool enabled);
	void setClearColor(const glm::vec4& color);
	void setClearColor(float r, float g, float b, float a = 1.0f);

	// Czas i tempo pracy
	// Pozwala ustawic docelowa liczbe klatek na sekunde (FPS), na podstawie
	// ktorej wyznaczany jest odstep czasu miedzy kolejnymi krokami timera.
	void setTargetFps(int fps);

	// Dostep do obiektu kamery w scenie 3D
	// Umozliwia konfiguracje pozycji, celu, katow oraz odczyt stanu kamery.
	Camera& getCamera();
	const Camera& getCamera() const;

private:
	// Okno i tryb wyswietlania (wewnetrzna obsluga FreeGLUT)
	// Inicjalizuje okno FreeGLUT, stosuje tryb pelnoekranowy lub okienkowy
	// oraz reaguje na zmiane rozmiaru okna przez uzytkownika.
	bool initWindowFreeGLUT(int argc, char** argv);
	void applyWindowMode();
	void handleReshape(int width, int height);

	// Rzutowanie i macierz widoku
	// Przelicza macierz rzutowania oraz dopasowuje viewport do aktualnych
	// wymiarow okna, a takze wyznacza macierz widoku kamery (glm::lookAt).
	void updateProjection();
	void applyViewMatrix();
	void resetCamera();

	// Obsluga wejscia (klawiatura i mysz)
	// Rejestruje funkcje odbierajace zdarzenia klawiatury i myszy z FreeGLUT
	// oraz reaguje na klawisze sterujace, strzalki i przeciaganie kursorem.
	void registerInputCallbacks();
	void unregisterInputCallbacks();
	void handleKeyDown(unsigned char key, int x, int y);
	void handleSpecialKey(int key, int x, int y);
	void handleMouseClick(int button, int state, int x, int y);
	void handleMouseMove(int x, int y);
	void handleMouseWheel(int wheel, int direction, int x, int y);

	// Petla glowna i rysowanie klatki
	// Aktualizuje czas deltaTime, planuje kolejne wywolanie czasomierza i zleca
	// przerysowanie okna, a w renderFrame() czysci bufory i ustawia widok.
	void updateTimer();
	void renderFrame();

	// Statyczne funkcje zwrotne (callbacki FreeGLUT)
	// Posrednicza miedzy interfejsem FreeGLUT a metodami obiektu Engine
	// za pomoca statycznego wskaznika s_instance.
	static void displayCallback();
	static void reshapeCallback(int width, int height);
	static void timerCallback(int value);
	static void keyboardCallback(unsigned char key, int x, int y);
	static void specialCallback(int key, int x, int y);
	static void mouseCallback(int button, int state, int x, int y);
	static void motionCallback(int x, int y);
	static void mouseWheelCallback(int wheel, int direction, int x, int y);

	// Pola stanu silnika
	// Przechowuje parametry okna, ustawienia graficzne, parametry kamery,
	// liczniki czasu oraz identyfikator okna i wskaznik instancji Engine.
	static Engine* s_instance;

	int m_windowId;
	int m_width;
	int m_height;
	int m_windowWidth;
	int m_windowHeight;
	bool m_isInitialized;
	bool m_fullscreen;

	ProjectionType m_projectionType;
	bool m_doubleBuffer;
	bool m_depthTestEnabled;
	glm::vec4 m_clearColor;

	int m_targetFps;
	int m_lastTimeMs;
	float m_deltaTime;

	Camera m_camera;
	int m_lastMouseX;
	int m_lastMouseY;
	bool m_mouseDragging;
};