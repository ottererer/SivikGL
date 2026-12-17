#pragma once
#include "sgl.h"
#include "FrameBuffer.h"
#include <algorithm>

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

	inline void fillTriangle(FrameBuffer& frameBuffer, const Vec2& a, const Vec2& b, const Vec2& c)
	{
		sgl::Vec2 topLeft = frameBuffer.clampCoordinate(sgl::Vec2{ smallest(a.x, b.x, c.x), smallest(a.y, b.y, c.y) });
		sgl::Vec2 bottomRight = frameBuffer.clampCoordinate(sgl::Vec2{ largest(a.x, b.x, c.x), largest(a.y, b.y, c.y) });

		float area = sgl::cross(b - a, c - a);
		if (area == 0.f)
		{
			return;
		}
		for (int x = static_cast<int>(topLeft.x); x <= static_cast<int>(bottomRight.x + 0.5f); ++x)
		{
			for (int y = static_cast<int>(topLeft.y); y <= static_cast<int>(bottomRight.y + 0.5f); ++y)
			{
				Vec2 p{ static_cast<float>(x) + 0.5f, static_cast<float>(y) + 0.5f };
				float alpha = sgl::cross(c - b, p - b) / area;
				float beta = sgl::cross(a - c, p - c) / area;
				float gamma = sgl::cross(b - a, p - a) / area;
				if (alpha >= 0.f && beta >= 0.f && gamma >= 0.f)
				{
					frameBuffer.putPixel(p, frameBuffer.color(127, 127, 127));
				}
			}
		}
	}
}