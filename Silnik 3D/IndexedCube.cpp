#include "IndexedCube.h"

IndexedCube::IndexedCube(float cubeSize)
	: Primitive(GL_TRIANGLES), size(1.0f) {
	buildGeometry(cubeSize);
}

float IndexedCube::GetSize() const {
	return size;
}

void IndexedCube::translate(const glm::vec3& offset) {
	m_modelMatrix = glm::translate(m_modelMatrix, offset);
}

void IndexedCube::rotate(float angleDeg, const glm::vec3& axis) {
	m_modelMatrix = glm::rotate(m_modelMatrix, glm::radians(angleDeg), axis);
}

void IndexedCube::scale(const glm::vec3& factors) {
	m_modelMatrix = glm::scale(m_modelMatrix, factors);
}

void IndexedCube::draw() const {
	applyModelMatrix();
	Primitive::Draw();
	restoreModelMatrix();
}

void IndexedCube::buildGeometry(float cubeSize) {
	size = (cubeSize > 0.0f) ? cubeSize : 1.0f;
	const float h = size * 0.5f;

	Clear();

	// 24 wierzcholki (po 4 na kazda z 6 scian), orientacja CCW na zewnatrz
	vertices = {
		// Sciana przednia (+Z): indeksy 0..3
		-h, -h,  h,
		 h, -h,  h,
		 h,  h,  h,
		-h,  h,  h,

		// Sciana tylna (-Z): indeksy 4..7
		 h, -h, -h,
		-h, -h, -h,
		-h,  h, -h,
		 h,  h, -h,

		 // Sciana lewa (-X): indeksy 8..11
		 -h, -h, -h,
		 -h, -h,  h,
		 -h,  h,  h,
		 -h,  h, -h,

		 // Sciana prawa (+X): indeksy 12..15
		  h, -h,  h,
		  h, -h, -h,
		  h,  h, -h,
		  h,  h,  h,

		  // Sciana gorna (+Y): indeksy 16..19
		  -h,  h,  h,
		   h,  h,  h,
		   h,  h, -h,
		  -h,  h, -h,

		  // Sciana dolna (-Y): indeksy 20..23
		  -h, -h, -h,
		   h, -h, -h,
		   h, -h,  h,
		  -h, -h,  h
	};

	// Wektory normalne (po jednym dla kazdego z 24 wierzcholkow)
	normals = {
		// +Z
		 0.0f,  0.0f,  1.0f,   0.0f,  0.0f,  1.0f,   0.0f,  0.0f,  1.0f,   0.0f,  0.0f,  1.0f,
		 // -Z
		  0.0f,  0.0f, -1.0f,   0.0f,  0.0f, -1.0f,   0.0f,  0.0f, -1.0f,   0.0f,  0.0f, -1.0f,
		  // -X
		  -1.0f,  0.0f,  0.0f,  -1.0f,  0.0f,  0.0f,  -1.0f,  0.0f,  0.0f,  -1.0f,  0.0f,  0.0f,
		  // +X
		   1.0f,  0.0f,  0.0f,   1.0f,  0.0f,  0.0f,   1.0f,  0.0f,  0.0f,   1.0f,  0.0f,  0.0f,
		   // +Y
			0.0f,  1.0f,  0.0f,   0.0f,  1.0f,  0.0f,   0.0f,  1.0f,  0.0f,   0.0f,  1.0f,  0.0f,
			// -Y
			 0.0f, -1.0f,  0.0f,   0.0f, -1.0f,  0.0f,   0.0f, -1.0f,  0.0f,   0.0f, -1.0f,  0.0f
	};

	// Kolory (po jednym dla kazdego z 24 wierzcholkow)
	colors = {
		// +Z (czerwony)
		0.95f, 0.25f, 0.25f,  0.95f, 0.25f, 0.25f,  0.95f, 0.25f, 0.25f,  0.95f, 0.25f, 0.25f,
		// -Z (cyjan)
		0.25f, 0.85f, 0.85f,  0.25f, 0.85f, 0.85f,  0.25f, 0.85f, 0.85f,  0.25f, 0.85f, 0.85f,
		// -X (zielony)
		0.25f, 0.85f, 0.35f,  0.25f, 0.85f, 0.35f,  0.25f, 0.85f, 0.35f,  0.25f, 0.85f, 0.35f,
		// +X (magenta)
		0.85f, 0.30f, 0.85f,  0.85f, 0.30f, 0.85f,  0.85f, 0.30f, 0.85f,  0.85f, 0.30f, 0.85f,
		// +Y (zolty)
		0.95f, 0.85f, 0.20f,  0.95f, 0.85f, 0.20f,  0.95f, 0.85f, 0.20f,  0.95f, 0.85f, 0.20f,
		// -Y (niebieski)
		0.25f, 0.45f, 0.95f,  0.25f, 0.45f, 0.95f,  0.25f, 0.45f, 0.95f,  0.25f, 0.45f, 0.95f
	};

	// Indeksy scian (6 scian * 2 trojkaty * 3 indeksy = 36 indeksow)
	indices = {
		 0,  1,  2,   0,  2,  3,   // +Z
		 4,  5,  6,   4,  6,  7,   // -Z
		 8,  9, 10,   8, 10, 11,   // -X
		12, 13, 14,  12, 14, 15,   // +X
		16, 17, 18,  16, 18, 19,   // +Y
		20, 21, 22,  20, 22, 23    // -Y
	};
}