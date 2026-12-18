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
	uint32_t color = 0xff000000;

	void render(const sgl::Mat4& viewProjection, const Mesh& mesh, int width, int height, sgl::FrameBuffer& frameBuffer);
};
