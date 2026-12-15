#pragma once
#include <GL/freeglut.h>
#include <glm/glm.hpp>

class FreeGlutObjects
{
public:
	// Rysowanie szescianu FreeGLUT
	// Rysuje szescian o zadanym rozmiarze, pozycji, obrocie, skali i kolorze
	// w trybie pelnym (solid) lub szkieletowym (wireframe).
	static void drawCube(
		float size = 1.0f,
		const glm::vec3& position = glm::vec3(0.0f),
		const glm::vec3& rotationDeg = glm::vec3(0.0f),
		const glm::vec3& scale = glm::vec3(1.0f),
		const glm::vec3& color = glm::vec3(0.8f, 0.8f, 0.8f),
		bool wireframe = false
	);

	// Rysowanie sfery FreeGLUT
	// Rysuje kule o zadanym promieniu oraz liczbie segmentow poludnikowych
	// i rownoleznikowych (slices, stacks).
	static void drawSphere(
		double radius = 0.75,
		int slices = 20,
		int stacks = 20,
		const glm::vec3& position = glm::vec3(0.0f),
		const glm::vec3& rotationDeg = glm::vec3(0.0f),
		const glm::vec3& scale = glm::vec3(1.0f),
		const glm::vec3& color = glm::vec3(0.4f, 0.7f, 1.0f),
		bool wireframe = false
	);

	// Rysowanie stozka FreeGLUT
	// Rysuje stozek o podanej srednicy podstawy i wysokosci z mozliwoscia
	// wyboru trybu pelnego lub szkieletowego.
	static void drawCone(
		double base = 0.7,
		double height = 1.5,
		int slices = 20,
		int stacks = 12,
		const glm::vec3& position = glm::vec3(0.0f),
		const glm::vec3& rotationDeg = glm::vec3(0.0f),
		const glm::vec3& scale = glm::vec3(1.0f),
		const glm::vec3& color = glm::vec3(1.0f, 0.6f, 0.2f),
		bool wireframe = false
	);

	// Rysowanie torusa FreeGLUT
	// Rysuje pierscien (torus) o zadanym promieniu wewnetrznym i zewnetrznym
	// oraz liczbie podzialow.
	static void drawTorus(
		double innerRadius = 0.25,
		double outerRadius = 0.75,
		int sides = 16,
		int rings = 24,
		const glm::vec3& position = glm::vec3(0.0f),
		const glm::vec3& rotationDeg = glm::vec3(0.0f),
		const glm::vec3& scale = glm::vec3(1.0f),
		const glm::vec3& color = glm::vec3(0.5f, 0.9f, 0.6f),
		bool wireframe = false
	);

	// Rysowanie czajniczka FreeGLUT
	// Klasyczny obiekt testowy FreeGLUT przydatny do sprawdzania
	// rzutowania, kamery oraz bufora glebokosci.
	static void drawTeapot(
		double size = 0.8,
		const glm::vec3& position = glm::vec3(0.0f),
		const glm::vec3& rotationDeg = glm::vec3(0.0f),
		const glm::vec3& scale = glm::vec3(1.0f),
		const glm::vec3& color = glm::vec3(0.9f, 0.8f, 0.4f),
		bool wireframe = false
	);

private:
	// Pomocnicze przygotowanie transformacji i koloru
	// Ustawia kolor oraz naklada przesuniecie, obrot i skale na stos
	// macierzy GL_MODELVIEW przed narysowaniem bryly.
	static void beginTransform(
		const glm::vec3& position,
		const glm::vec3& rotationDeg,
		const glm::vec3& scale,
		const glm::vec3& color
	);

	// Pomocnicze zamkniecie transformacji
	// Przywraca poprzednia macierz z stosu GL_MODELVIEW.
	static void endTransform();
};