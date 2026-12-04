#include "ViewerWindow.h"
#include "OpenglRenderSystem.h"
#include "GeometryPrimitives.h"

#include <glm/gtc/matrix_transform.hpp>

// Яку фігуру зараз показуємо (перемикається клавішею Space)
enum class Shape
{
	Pyramid,
	Cube
};

void renderScene(OpenglRenderSystem& rs, Shape shape)
{
	static const auto& cubeData = GeometryPrimitives::createCubeVertices();
	static const auto& pyramidData = GeometryPrimitives::createPyramidVertices();

	if (shape == Shape::Pyramid)
		rs.renderTriangleSoup(pyramidData);
	else
		rs.renderTriangleSoup(cubeData);
}

void moveCube(OpenglRenderSystem& rs, glm::vec3 offset)
{
	rs.setViewMatrix(glm::translate(rs.getViewMatrix(), offset));
}

// Обертання фігури навколо власного центру (змінюється світова матриця)
void rotateShape(OpenglRenderSystem& rs, float angleDegrees, glm::vec3 axis)
{
	rs.setWorldMatrix(glm::rotate(rs.getWorldMatrix(), glm::radians(angleDegrees), axis));
}

int main()
{
	constexpr int width = 640;
	constexpr int height = 480;

	OpenglRenderSystem rs;
	ViewerWindow window("MeshViewer", width, height);

	Shape currentShape = Shape::Pyramid;

	window.setKeyCallback([&rs, &currentShape, &window](KeyCode key, Action action, Modifier mods)
	{
		// реагуємо лише на натискання та утримання клавіші, а не на відпускання
		if (action == Action::Release)
			return;

		// Стрілки — переміщення фігури
		if (key == KeyCode::UP)
			moveCube(rs, { 0, 0.1, 0 });

		if (key == KeyCode::DOWN)
			moveCube(rs, { 0, -0.1, 0 });

		if (key == KeyCode::LEFT)
			moveCube(rs, { 0.1, 0, 0 });

		if (key == KeyCode::RIGHT)
			moveCube(rs, { -0.1, 0, 0 });

		// W/S/A/D — обертання фігури, щоб роздивитися її з усіх боків
		if (key == KeyCode::W)
			rotateShape(rs, -10.0f, { 1, 0, 0 });

		if (key == KeyCode::S)
			rotateShape(rs, 10.0f, { 1, 0, 0 });

		if (key == KeyCode::A)
			rotateShape(rs, 10.0f, { 0, 1, 0 });

		if (key == KeyCode::D)
			rotateShape(rs, -10.0f, { 0, 1, 0 });

		// Space — перемикання піраміда / куб
		if (key == KeyCode::Space && action == Action::Press)
			currentShape = (currentShape == Shape::Pyramid) ? Shape::Cube : Shape::Pyramid;

		// Escape — закрити вікно
		if (key == KeyCode::ESCAPE)
			glfwSetWindowShouldClose(window.getGLFWHandle(), GLFW_TRUE);
	});

	rs.init();
	rs.setupLight(0, glm::vec3( 0,5,0 ), glm::vec3( 1,0,0 ), glm::vec3( 0,1,0 ), glm::vec3( 0,0,1 ));
	rs.turnLight(0, true);

	glm::vec3 cameraPosition(0.0f, 0.0f, -3.0f);
	glm::vec3 lookAtCenter(0.0f, 0.0f, 0.0f);
	glm::vec3 cameraUpVector(0.0f, 1.0f, 0.0f);

	glm::mat4 viewMatrix = glm::lookAt(cameraPosition, lookAtCenter, cameraUpVector);
	rs.setViewMatrix(viewMatrix);

	glm::mat4 projMatrix = glm::perspective(glm::radians(60.0f), float(width) / float(height), 0.1f, 500.f);
	rs.setProjectionMatrix(projMatrix);

	// Початковий поворот, щоб одразу було видно, що фігура об'ємна
	rotateShape(rs, -20.0f, { 1, 0, 0 });
	rotateShape(rs, 30.0f, { 0, 1, 0 });

	while (!glfwWindowShouldClose(window.getGLFWHandle()))
	{
		rs.setViewport(0, 0, window.getWidth(), window.getHeight());
		rs.clearDisplay(0.5f, 0.5f, 0.5f);
		renderScene(rs, currentShape);
		glfwSwapBuffers(window.getGLFWHandle());
		glfwWaitEvents();
	}

	return 0;
}
