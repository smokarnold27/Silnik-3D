#include "Engine.h"
#include <iostream>

int main(int argc, char** argv) {
	Engine engine(800, 600);

	engine.setFullscreen(false);
	engine.setProjectionType(ProjectionType::Perspective);
	engine.setTargetFps(60);
	engine.setDoubleBuffer(true);
	engine.setDepthTestEnabled(true);
	engine.setClearColor(0.12f, 0.14f, 0.18f, 1.0f);

	if (!engine.init(argc, argv)) {
		std::cerr << "Nie udalo sie zainicjalizowac silnika." << std::endl;
		return -1;
	}

	engine.run();
	return 0;
}