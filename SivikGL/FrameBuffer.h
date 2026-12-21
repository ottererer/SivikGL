#pragma once

#include <vector>
#include <cstdint>
#include "sgl.h"

namespace sgl
{
	class FrameBuffer
	{
	public:
		int getWidth() { return width; }
		int getHeight() { return height; }

		std::vector<uint32_t> getPixels() { return pixels; }
		std::vector<float> getDepth() { return depth; }

		void resize(int w, int h);

		void clear() {
			for (int i = 0; i < pixels.size(); ++i) {
				pixels[i] = 0xFFFFFFFF;
				depth[i] = 0.f;
			}
		}

		void gradient();

		Vec2 clampCoordinate(Vec2 v)
		{  
			float widthF = static_cast<float>(width);
			float heightF = static_cast<float>(height);

			v.x = clamp(v.x, 0.f, widthF - 1.f);
			v.y = clamp(v.y, 0.f, heightF - 1.f);
			return v;
		}

		uint32_t color(int red, int green, int blue)
		{
			red = clamp(red, 0, 255); green = clamp(green, 0, 255); blue = clamp(blue, 0, 255);
			return (red << 16) | (green << 8) | blue;
		}

		void putPixel(int i, uint32_t color)
		{
			if (i < 0 || i >= pixels.size()) return;
			pixels[i] = color;
		}

		void putPixel(int x, int y, uint32_t color)
		{
			if (x < 0 || y < 0 || x >= width || y >= height) return;
			pixels[indexOf(x, y)] = color;
		}
		void putPixel(sgl::Vec2 pos, uint32_t color) { putPixel(static_cast<int>(pos.x), static_cast<int>(pos.y), color); }

		void putDepth(int x, int y, float value)
		{
			if (x < 0 || y < 0 || x >= width || y >= height) return;
			depth[indexOf(x, y)] = value;
		}
		void putDepth(sgl::Vec2 pos, float value) { putDepth(static_cast<int>(pos.x), static_cast<int>(pos.y), value); }

		float depthAt(int x, int y)
		{
			if (x < 0 || y < 0 || x >= width || y >= height) return 0.f;
			return depth[indexOf(x, y)];
		}
		float depthAt(sgl::Vec2 pos) { return depthAt(static_cast<int>(pos.x), static_cast<int>(pos.y)); }

		void drawRect(int x, int y, int width, int height, uint32_t color);
		void drawRect(int x, int y, int width, int height) { drawRect(x, y, width, height, 0xff000000); }

		void drawLine(int x0, int y0, int x1, int y1, uint32_t color);
		void drawLine(sgl::Vec2 start, sgl::Vec2 end, uint32_t color) { drawLine(static_cast<int>(start.x), static_cast<int>(start.y), static_cast<int>(end.x), static_cast<int>(end.y), color); }
		void drawLine(int x0, int y0, int x1, int y1) { drawLine(x0, y0, x1, y1, 0xff000000); }
		void drawLine(sgl::Vec2 start, sgl::Vec2 end) { drawLine(static_cast<int>(start.x), static_cast<int>(start.y), static_cast<int>(end.x), static_cast<int>(end.y), 0xff000000); }

	private:
		int width = 0, height = 0;
		std::vector<uint32_t> pixels;
		std::vector<float> depth;

		int clamp(int value, int min, int max)
		{
			if (value > max) {
				return max;
			}
			else if (value < min) {
				return min;
			}
			return value;
		}

		float clamp(float value, float min, float max)
		{
			if (value > max) {
				return max;
			}
			else if (value < min) {
				return min;
			}
			return value;
		}

		int xOf(int i) { return i % width; }
		int yOf(int i) { return i / width; }
		int indexOf(float x, float y) { return static_cast<int>(x) + static_cast<int>(y) * width; }
		int indexOf(int x, int y) { return x + y * width; }
	};
};
