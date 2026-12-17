#include "App.h"

void App::setup()
{
	Mesh cube;
	cube.vertices = {
		{ -1.f, -1.f, -1.f },{ 1.f, -1.f, -1.f },{ 1.f, -1.f,  1.f },{ -1.f, -1.f,  1.f },
		{ -1.f,  1.f, -1.f },{ 1.f,  1.f, -1.f },{ 1.f,  1.f,  1.f },{ -1.f,  1.f,  1.f },
	};
	cube.indices = {
		0,1,2,  0,2,3,   // bottom   (y = -1)
		4,5,6,  4,6,7,   // top      (y = +1)
		3,2,6,  3,6,7,   // front    (z = +1)
		0,1,5,  0,5,4,   // back     (z = -1)
		0,3,7,  0,7,4,   // left     (x = -1)
		1,2,6,  1,6,5,   // right    (x = +1)
	};
	meshes.push_back(cube);

	instances.push_back(Instance{ 0, sgl::translate({ -2.f, 0.f, 4.f }) });

	Mesh tetrahedron;
	tetrahedron.vertices = {
		{ 0.f, 1.f, 0.f },{ -1.f, -1.f, 1.f },{ 1.f, -1.f, 1.f },{ 0.f, -1.f, -1.f },
	};
	tetrahedron.indices = {
		0,1,2,  0,2,3,  0,3,1,  1,3,2
	};
	meshes.push_back(tetrahedron);

	instances.push_back(Instance{ 1, sgl::translate({ 2.f, 0.f, 4.f }) });
}

void App::update(HWND window, float deltaTime)
{
	fpsAccumulator += deltaTime;
	++fpsFrames;
	if (fpsAccumulator >= 0.5) {
		double fps = static_cast<double>(fpsFrames) / fpsAccumulator;
		std::string title = "SivikGL - FPS: " + std::to_string(static_cast<int>(fps));
		SetWindowTextA(window, title.c_str());
		fpsAccumulator = 0.0;
		fpsFrames = 0;
	}

	for (Instance& instance : instances)
	{
		instance.model = instance.model * sgl::rotate(0.5f * deltaTime, sgl::Vec3{ 0.5f, 1.f, 0.f });
	}
}

void App::render()
{
	frameBuffer.clear();
	for (Instance& instance : instances)
	{
		instance.render(focalLength, meshes[instance.meshIndex], frameBuffer.getWidth(), frameBuffer.getHeight(), frameBuffer);
	}
}

void App::blit(HDC hdc)
{
	BITMAPINFO bmi{};
	bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bmi.bmiHeader.biWidth = frameBuffer.getWidth();
	bmi.bmiHeader.biHeight = -frameBuffer.getHeight();
	bmi.bmiHeader.biPlanes = 1;
	bmi.bmiHeader.biBitCount = 32;
	bmi.bmiHeader.biCompression = BI_RGB;

	StretchDIBits(hdc,
		0, 0, frameBuffer.getWidth(), frameBuffer.getHeight(),
		0, 0, frameBuffer.getWidth(), frameBuffer.getHeight(),
		frameBuffer.getPixels().data(), &bmi, DIB_RGB_COLORS, SRCCOPY);
}

void App::present(HWND window)
{
	HDC hdc = GetDC(window);

	blit(hdc);

	ReleaseDC(window, hdc);
}