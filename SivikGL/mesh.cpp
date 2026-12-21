#include "Mesh.h"


void Instance::render(const sgl::Mat4& viewProjection, const Mesh& mesh, int width, int height, sgl::FrameBuffer& frameBuffer) {
	sgl::Mat4 mvp = viewProjection * model;

	std::vector<sgl::Vec4> clipSpace(mesh.vertices.size());
	for (int i = 0; i < mesh.vertices.size(); ++i)
	{
		clipSpace[i] = mvp * sgl::Vec4{ mesh.vertices[i].x, mesh.vertices[i].y, mesh.vertices[i].z, 1.f };
	}

	for (int i = 0; i + 2 < mesh.indices.size(); i += 3)
	{
		std::vector<sgl::Vec4> triangle = {
			clipSpace[mesh.indices[i]],
			clipSpace[mesh.indices[i + 1]],
			clipSpace[mesh.indices[i + 2]]
		};
		triangle = sgl::sutherlandHodgmanClip(triangle, sgl::Plane{ sgl::Vec4{ 0.f, 0.f, 0.f, 1.f }, -0.1f });
		if (triangle.empty()) continue;

		std::vector<sgl::ScreenVertex> points;
		for (auto vertex : triangle)
		{
			float inverseW = 1.f / vertex.w;
			points.push_back(sgl::ScreenVertex{
				sgl::Vec2{
				(vertex.x * inverseW + 1.f) * 0.5f * static_cast<float>(width),
				(1.f - vertex.y * inverseW) * 0.5f * static_cast<float>(height)
				}, 1.f / vertex.w });
		}

		for (int j = 1; j + 1 < points.size(); ++j) {
			sgl::fillTriangle(frameBuffer, points[0], points[j], points[j + 1], color);

		}
	}
}