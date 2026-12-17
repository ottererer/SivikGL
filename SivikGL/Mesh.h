#pragma once
#include <vector>
#include "sgl.h"
#include "FrameBuffer.h"
#include "rasterizer.h"

struct Mesh {
	std::vector<sgl::Vec3> vertices;
	std::vector<int> indices;
};

struct Instance {
	int meshIndex;
	sgl::Mat4 model;

	void render(float focalLength, const Mesh& mesh, int width, int height, sgl::FrameBuffer& frameBuffer);
};
