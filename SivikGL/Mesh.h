#pragma once
#include <vector>
#include "sgl.h"
#include "FrameBuffer.h"
#include "rasterizer.h"

struct Light
{
	sgl::Vec3 position;
	sgl::Color color;
};

struct Mesh {
	std::vector<sgl::Vec3> vertices;
	std::vector<int> indices;
};

struct Instance {
	int meshIndex;
	sgl::Mat4 model;
	sgl::Color color;

	void render(const sgl::Mat4& viewProjection, const Mesh& mesh, int width, int height, sgl::FrameBuffer& frameBuffer, const Light& light);

	sgl::Vec3 worldPosition(sgl::Vec3 vector);
};
