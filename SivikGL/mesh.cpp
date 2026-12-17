#include "Mesh.h"
#include <iostream>


void Instance::render(float focalLength, const Mesh& mesh, int width, int height, sgl::FrameBuffer& frameBuffer) {
	sgl::Mat4 mvp = sgl::pinhole(focalLength, width, height) * model;

	std::vector<sgl::Vec2> pixels(mesh.vertices.size());
	for (int i = 0; i < mesh.vertices.size(); ++i) {
		sgl::Vec4 camera = mvp * sgl::Vec4{ mesh.vertices[i].x, mesh.vertices[i].y, mesh.vertices[i].z, 1.f };

		float inverseW = 1.f / camera.w;
		pixels[i] = sgl::Vec2{
			(camera.x * inverseW + 1.f) * 0.5f * static_cast<float>(width),
			(1.f - camera.y * inverseW) * 0.5f * static_cast<float>(height)
		};
	}

	for (int i = 0; i + 2 < mesh.indices.size(); i += 3)
	{
		sgl::Vec2 a = pixels[mesh.indices[i]];
		sgl::Vec2 b = pixels[mesh.indices[i + 1]];
		sgl::Vec2 c = pixels[mesh.indices[i + 2]];

		frameBuffer.drawLine(a, b);
		frameBuffer.drawLine(b, c);
		frameBuffer.drawLine(c, a);
		std::cout << "Triangle: " << a.x << ", " << a.y << " - " << b.x << ", " << b.y << " - " << c.x << ", " << c.y << std::endl;
	}
}