#include "Mesh.h"
#include <cstdio>


void Instance::render(const sgl::Mat4& viewProjection, const Mesh& mesh, int width, int height, sgl::FrameBuffer& frameBuffer, const Light& light) {
	sgl::Mat4 mvp = viewProjection * model;

	std::vector<sgl::Vec4> clipSpace(mesh.vertices.size());
	for (int i = 0; i < mesh.vertices.size(); ++i)
	{
		clipSpace[i] = mvp * sgl::Vec4{ mesh.vertices[i].x, mesh.vertices[i].y, mesh.vertices[i].z, 1.f };
	}

	for (int i = 0; i + 2 < mesh.indices.size(); i += 3)
	{
		std::vector<sgl::Vec4> polygon = {
			clipSpace[mesh.indices[i]],
			clipSpace[mesh.indices[i + 1]],
			clipSpace[mesh.indices[i + 2]]
		};

		sgl::Vec3 a = worldPosition(mesh.vertices[mesh.indices[i]]);
		sgl::Vec3 b = worldPosition(mesh.vertices[mesh.indices[i + 1]]);
		sgl::Vec3 c = worldPosition(mesh.vertices[mesh.indices[i + 2]]);

		sgl::Vec3 normal = sgl::cross(b - a, c - a).normalize();
		sgl::Vec3 incident = (light.position - ((a + b + c) / 3.f)).normalize();
		sgl::Color phongColor = color * sgl::Color{ 0.2f, 0.2f, 0.2f } + (color * light.color * sgl::dot(incident, normal)).clamped();
		//phongColor = sgl::Color{ 1.f, 1.f, 1.f } * sgl::dot(incident, normal);

		polygon = sgl::sutherlandHodgmanClip(polygon, sgl::Plane{ sgl::Vec4{ 0.f, 0.f, 0.f, 1.f }, -0.1f });
		if (polygon.empty()) continue;

		std::vector<sgl::ScreenVertex> points;
		for (auto vertex : polygon)
		{
			float inverseW = 1.f / vertex.w;
			points.push_back(sgl::ScreenVertex{
				sgl::Vec2{
				(vertex.x * inverseW + 1.f) * 0.5f * static_cast<float>(width),
				(1.f - vertex.y * inverseW) * 0.5f * static_cast<float>(height)
				}, 1.f / vertex.w });
		}

		for (int j = 1; j + 1 < points.size(); ++j) {
			sgl::fillTriangle(frameBuffer, points[0], points[j], points[j + 1], phongColor);

		}
	}
}

sgl::Vec3 Instance::worldPosition(sgl::Vec3 vector)
{
	sgl::Vec4 worldVec = model * sgl::Vec4{ vector.x, vector.y, vector.z, 1.f };
	return (sgl::Vec3{ worldVec.x, worldVec.y, worldVec.z } / worldVec.w);
}