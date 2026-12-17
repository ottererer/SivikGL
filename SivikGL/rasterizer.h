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
		float invArea = 1.f / area;

		float dxAlpha = (b.y - c.y) * invArea, dyAlpha = (c.x - b.x) * invArea;
		float dxbeta = (c.y - a.y) * invArea, dyBeta = (a.x - c.x) * invArea;
		float dxGamma = (a.y - b.y) * invArea, dyGamma = (b.x - a.x) * invArea;

		Vec2 start = Vec2{ topLeft.x + 0.5f, topLeft.y + 0.5f };
		float alphaRow = sgl::cross(c - b, start - b) * invArea;
		float betaRow = sgl::cross(a - c, start - c) * invArea;
		float gammaRow = sgl::cross(b - a, start - a) * invArea;

		for (int y = static_cast<int>(topLeft.y); y <= static_cast<int>(bottomRight.y + 0.5f); ++y)
		{
			float alpha = alphaRow, beta = betaRow, gamma = gammaRow;
			for (int x = static_cast<int>(topLeft.x); x <= static_cast<int>(bottomRight.x + 0.5f); ++x)
			{
				if (alpha >= 0.f && beta >= 0.f && gamma >= 0.f)
				{
					frameBuffer.putPixel(x, y, frameBuffer.color(127, 127, 127));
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
}