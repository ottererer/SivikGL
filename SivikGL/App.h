#pragma once
#include "framework.h"
#include "FrameBuffer.h"
#include "Mesh.h"
#include <vector>
#include <cmath>

struct App {
	sgl::FrameBuffer frameBuffer;
	std::vector<Mesh> meshes;
	std::vector<Instance> instances;

	float focalLength = 1.f;

	void setup();

	void update(float deltaTime);

	void render();

	void blit(HDC hdc);

	void present(HWND hWnd);
};