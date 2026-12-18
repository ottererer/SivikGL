#include "Mesh.h"


void Instance::render(const sgl::Mat4& viewProjection, const Mesh& mesh, int width, int height, sgl::FrameBuffer& frameBuffer) {
	sgl::Mat4 mvp = viewProjection * model;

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

		sgl::fillTriangle(frameBuffer, a, b, c, color);
		//frameBuffer.drawLine(static_cast<int>(a.x), static_cast<int>(a.y), static_cast<int>(b.x), static_cast<int>(b.y), 0xff000000);
		//frameBuffer.drawLine(static_cast<int>(b.x), static_cast<int>(b.y), static_cast<int>(c.x), static_cast<int>(c.y), 0xff000000);
		//frameBuffer.drawLine(static_cast<int>(c.x), static_cast<int>(c.y), static_cast<int>(a.x), static_cast<int>(a.y), 0xff000000);
	}
}