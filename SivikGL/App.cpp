#include "App.h"

void App::setup()
{
	camera = Camera{};
	viewProjection = sgl::pinhole(focalLength, frameBuffer.getWidth(), frameBuffer.getHeight());

	light = Light{ camera.position, sgl::Color{ 1.f, 1.f, 1.f } };

	Mesh plane = objParser.loadObj("assets/plane.obj");
	meshes.push_back(plane);

	instances.push_back(Instance{ 0, sgl::translate({ 0.f, -1.01f, 4.f }), sgl::Color{ 0.5f, 1.f, 0.5f } });

	Mesh cube = objParser.loadObj("assets/cube.obj");
	meshes.push_back(cube);

	instances.push_back(Instance{ 1, sgl::translate({ -4.f, 0.f, 4.f }), sgl::Color{ 1.f, 1.f, 0.5f } });

	Mesh sphere = objParser.loadObj("assets/sphere.obj");
	meshes.push_back(sphere);

	instances.push_back(Instance{ 2, sgl::translate({ 4.f, 0.f, 4.f }), sgl::Color{ 1.f, 0.5f, 1.f } });

	Mesh teapot = objParser.loadObj("assets/utah_teapot.obj");
	meshes.push_back(teapot);

	instances.push_back(Instance{
		3,
		sgl::translate({ 0.f, -1.01f, 8.f }) * sgl::rotate(0.5f, { 0.f, 1.f, 0.f }),
		sgl::Color{ 0.8f, 0.8f, 0.8f }
		});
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

	camera.pitch = std::clamp(camera.pitch, -1.5f, 1.5f);

	sgl::Mat4 rotation = sgl::rotate(camera.yaw, sgl::Vec3{ 0.f, 1.f, 0.f }) * sgl::rotate(camera.pitch, sgl::Vec3{ 1.f, 0.f, 0.f });
	sgl::Mat4 viewMatrix = rotation.transpose();
	viewMatrix.col4 = viewMatrix * sgl::Vec4{ -camera.position.x, -camera.position.y, -camera.position.z, 1.f };

	sgl::Vec3 forward = { rotation.col3.x, rotation.col3.y, rotation.col3.z };
	sgl::Vec3 right = { rotation.col1.x, rotation.col1.y, rotation.col1.z };
	sgl::Vec3 up = { rotation.col2.x, rotation.col2.y, rotation.col2.z };

	if (keys['W']) camera.position = camera.position + forward * speed * deltaTime;
	if (keys['S']) camera.position = camera.position - forward * speed * deltaTime;
	if (keys['A']) camera.position = camera.position - right * speed * deltaTime;
	if (keys['D']) camera.position = camera.position + right * speed * deltaTime;
	if (keys['Q']) camera.position = camera.position - up * speed * deltaTime;
	if (keys['E']) camera.position = camera.position + up * speed * deltaTime;
	light.position = camera.position;

	viewProjection = sgl::pinhole(focalLength, frameBuffer.getWidth(), frameBuffer.getHeight()) * viewMatrix;

	//for (Instance& instance : instances)
	//{
	//	instance.model = instance.model * sgl::rotate(0.5f * deltaTime, sgl::Vec3{ 0.5f, 1.f, 0.f });
	//}
}

void App::render()
{
	frameBuffer.clear();
	for (Instance& instance : instances)
	{
		instance.render(viewProjection, meshes[instance.meshIndex], frameBuffer.getWidth(), frameBuffer.getHeight(), frameBuffer, light);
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