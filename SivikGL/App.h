#pragma once
#include "framework.h"
#include "FrameBuffer.h"
#include "Mesh.h"
#include <vector>
#include <cmath>
#include <string>

struct App {
	sgl::FrameBuffer frameBuffer;
	std::vector<Mesh> meshes;
	std::vector<Instance> instances;

	float focalLength = 1.f;

	double fpsAccumulator = 0.0;
	int fpsFrames = 0;

	void setup();

	void update(HWND window, float deltaTime);

	void render();

	void blit(HDC hdc);

	void present(HWND window);
};