#include "FrameBuffer.h"

namespace sgl
{
	void FrameBuffer::resize(int w, int h)
	{
		width = w;
		height = h;

		pixels.assign(std::size_t(w) * h, 0xFF000000);
		depth.assign(std::size_t(w) * h, 0.f);
	}

	void FrameBuffer::gradient()
	{
		for (int i = 0; i < width * height; ++i) {
			int x = xOf(i);
			int y = yOf(i);

			int red = static_cast<int>(255.f * (static_cast<float>(x + y) / static_cast<float>(width + height)));
			int blue = static_cast<int>(255.f * (static_cast<float>((width + height) - (x + y)) / static_cast<float>(width + height)));

			putPixel(i, sgl::color(red, 0, blue));
		}
	}

	void FrameBuffer::drawRect(int x, int y, int width, int height, uint32_t color)
	{
		for (int i = x; i < x + width; ++i) {
			for (int j = y; j < y + height; ++j) {
				putPixel(i, j, color);
			}
		}
	}

	void FrameBuffer::drawLine(int x0, int y0, int x1, int y1, uint32_t color)
	{
		int dx = std::abs(x1 - x0);
		int sx = (x0 < x1) ? 1 : -1;
		int dy = -std::abs(y1 - y0);
		int sy = (y0 < y1) ? 1 : -1;
		int error = dx + dy;

		while (true) {
			putPixel(x0, y0, color);
			int e2 = 2 * error;
			if (e2 >= dy) {
				if (x0 == x1) break;
				error += dy;
				x0 += sx;
			}
			if (e2 <= dx) {
				if (y0 == y1) break;
				error += dx;
				y0 += sy;
			}
		}
	}
};
