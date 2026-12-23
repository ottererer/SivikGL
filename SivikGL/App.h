#pragma once
#include "framework.h"
#include "FrameBuffer.h"
#include "Mesh.h"
#include <vector>
#include <cmath>
#include <string>

struct Camera
{
	sgl::Vec3 position = { 0.f, 0.f, 0.f };
	float yaw = 0.f;
	float pitch = 0.f;
};

struct App
{
	sgl::FrameBuffer frameBuffer;
	std::vector<Mesh> meshes;
	std::vector<Instance> instances;

	Light light;

	Camera camera;
	sgl::Mat4 viewProjection;

	bool keys[256] = {};
	sgl::Vec2 lastMouse = {};
	bool dragging = false;
	float speed = 3.f;
	float mouseSensitivity = 0.005f;

	float focalLength = 1.f;

	double fpsAccumulator = 0.0;
	int fpsFrames = 0;

	void setup();

	void update(HWND window, float deltaTime);

	void render();

	void blit(HDC hdc);

	void present(HWND window);

	std::vector<Mesh> getMeshes() { return meshes; }
	std::vector<Instance> getInstances() { return instances; }

	void addMesh(Mesh mesh) { meshes.push_back(mesh); }
	void addInstance(Instance instance) { instances.push_back(instance); }
};