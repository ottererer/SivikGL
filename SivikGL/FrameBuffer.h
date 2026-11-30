#pragma once

#include <vector>
#include <cstdint>
#include "Vector2.h"

class FrameBuffer
{
public:
	int getWidth() { return width; }
	int getHeight() { return height; }

	std::vector<uint32_t> getPixels() { return pixels; }

	void resize(int w, int h);

	void clear() { for (auto& pixel : pixels) {	pixel = 0xFF000000;	} }

	void gradient();

	uint32_t color(int red, int green, int blue)
	{
		red = clamp(red, 0, 255); green = clamp(green, 0, 255); green = clamp(green, 0, 255);
		return (red << 16) | (green << 8) | blue;
	}

	void putPixel(int i, uint32_t color)
	{
		if (i < 0 || i > pixels.size()) return;
		pixels[i] = color;
	}

	void putPixel(int x, int y, uint32_t color)
	{
		if (x < 0 || y < 0 || x > width || y > height) return;
		pixels[indexOf(x, y)] = color;
	}

	void putPixel(Vector2 pos, uint32_t color)
	{
		if (pos.x < 0 || pos.y < 0 || pos.x > width || pos.y > height) return;
		pixels[indexOf(pos.x, pos.y)] = color;
	}

	void drawRect(int x, int y, int width, int height, uint32_t color);
	void drawRect(int x, int y, int width, int height) { drawRect(x, y, width, height, 0xff000000); }

	void drawLine(int x0, int y0, int x1, int y1, uint32_t color);
	void drawLine(Vector2 start, Vector2 end, uint32_t color) { drawLine(start.x, start.y, end.x, end.y, color); }
	void drawLine(int x0, int y0, int x1, int y1) { drawLine(x0, y0, x1, y1, 0xff000000); }
	void drawLine(Vector2 start, Vector2 end) { drawLine(start.x, start.y, end.x, end.y, 0xff000000); }

private:
	int width = 0, height = 0;
	std::vector<uint32_t> pixels;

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

	int xOf(int i) { return i % width; }
	int yOf(int i) { return i / width;  }
	int indexOf(int x, int y) { return x + y * width; }
};