#pragma once
#include "sgl.h"
#include "FrameBuffer.h"
#include <algorithm>
#include <vector>

namespace sgl
{
	inline float smallest(float a, float b, float c)
	{
		float smallest = a;
		if (b < smallest)
		{
			smallest = b;
		}
		if (c < smallest)
		{
			smallest = c;
		}
		return smallest;
	}

	inline float largest(float a, float b, float c)
	{
		float largest = a;
		if (b > largest)
		{
			largest = b;
		}
		if (c > largest)
		{
			largest = c;
		}
		return largest;
	}

	inline void fillTriangle(FrameBuffer& frameBuffer, const ScreenVertex& va, const ScreenVertex& vb, const ScreenVertex& vc, uint32_t color)
	{
		sgl::Vec2 a = va.position, b = vb.position, c = vc.position;
		sgl::Vec2 topLeft = frameBuffer.clampCoordinate(sgl::Vec2{ smallest(a.x, b.x, c.x), smallest(a.y, b.y, c.y) });
		sgl::Vec2 bottomRight = frameBuffer.clampCoordinate(sgl::Vec2{ largest(a.x, b.x, c.x), largest(a.y, b.y, c.y) });
		int x0 = static_cast<int>(topLeft.x);
		int y0 = static_cast<int>(topLeft.y);
		int x1 = static_cast<int>(bottomRight.x + 0.5f);
		int y1 = static_cast<int>(bottomRight.y + 0.5f);

		float area = sgl::cross(b - a, c - a);
		if (area == 0.f)
		{
			return;
		}
		float invArea = 1.f / area;

		float dxAlpha = (b.y - c.y) * invArea, dyAlpha = (c.x - b.x) * invArea;
		float dxbeta = (c.y - a.y) * invArea, dyBeta = (a.x - c.x) * invArea;
		float dxGamma = (a.y - b.y) * invArea, dyGamma = (b.x - a.x) * invArea;

		Vec2 start = Vec2{ static_cast<float>(x0) + 0.5f, static_cast<float>(y0) + 0.5f};
		float alphaRow = sgl::cross(c - b, start - b) * invArea;
		float betaRow = sgl::cross(a - c, start - c) * invArea;
		float gammaRow = sgl::cross(b - a, start - a) * invArea;

		for (int y = y0; y <= y1; ++y)
		{
			float alpha = alphaRow, beta = betaRow, gamma = gammaRow;
			for (int x = x0; x <= x1; ++x)
			{
				if (alpha >= 0.f && beta >= 0.f && gamma >= 0.f)
				{
					float depth = alpha * va.depth + beta * vb.depth + gamma * vc.depth;
					if (depth > frameBuffer.depthAt(x, y)) {
						frameBuffer.putDepth(x, y, depth);
						frameBuffer.putPixel(x, y, color);
					}
				}
				alpha += dxAlpha;
				beta += dxbeta;
				gamma += dxGamma;
			}
			alphaRow += dyAlpha;
			betaRow += dyBeta;
			gammaRow += dyGamma;
		}
	}
	inline void fillTriangle(FrameBuffer& frameBuffer, const ScreenVertex& va, const ScreenVertex& vb, const ScreenVertex& vc, sgl::Color color)
	{
		fillTriangle(frameBuffer, va, vb, vc, color.get());
	}

	constexpr bool isInside(const Vec4& vertex, const Plane& clippingPlane)
	{
		return sgl::dot(vertex, clippingPlane.normal) + clippingPlane.distance >= 0.f;
	}

	constexpr Vec4 intersection(Vec4 first, Vec4 second, const Plane& clippingPlane)
	{
		float dFirst = sgl::dot(first, clippingPlane.normal) + clippingPlane.distance;
		float t = dFirst / (dFirst - (sgl::dot(second, clippingPlane.normal) + clippingPlane.distance));
		return first + t * (second - first);
	}

	constexpr std::vector<Vec4> sutherlandHodgmanClip(const std::vector<Vec4>& vertices, Plane clippingPlane)
	{
		if (vertices.empty()) {
			return {};
		}

		std::vector<Vec4> output{};

		for (int i = 0; i < vertices.size(); ++i)
		{
			const Vec4& p = vertices[i];
			const Vec4& q = vertices[(i + 1) % vertices.size()];

			const bool pIn = isInside(p, clippingPlane);
			const bool qIn = isInside(q, clippingPlane);

			if (pIn) output.push_back(p);
			if (pIn != qIn) output.push_back(intersection(p, q, clippingPlane));
		}

		return output;
	}
	static_assert(sutherlandHodgmanClip({ Vec4{ 2.f, 0.f, 4.f, 4.f }, Vec4{ 6.f, 0.f, 0.f, 0.f }, Vec4{ 0.f, 4.f, 4.f, 4.f } },
		Plane{ Vec4{ 0.f, 0.f, 0.f, 1.f }, -1.f })
		== std::vector<Vec4>{ Vec4{ 2.f, 0.f, 4.f, 4.f }, Vec4{ 5.f, 0.f, 1.f, 1.f }, Vec4{ 4.5f, 1.f, 1.f, 1.f }, Vec4{ 0.f, 4.f, 4.f, 4.f } });
}