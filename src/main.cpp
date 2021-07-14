#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

#include <stdio.h>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

#include <chrono>

#include <GL/glew.h>
#include <GLFW/glfw3.h>


#include "Error.h"
#include "Shaders.h"
#include "Camera.h"
#include "RectangleRenderer.h"
#include "Rectangle.h"
#include "TextLabel.h"
#include "TextRenderer.h"
#include "RenderElement.h"
#include "Bezier.h"
#include "BezierRenderer.h"
#include "IconRenderer.h"
#include "GUIRenderer.h"
#include "Icon.h"

#include "BaseWindow.h"

#include "gtc/random.hpp"


//TODO: create shader class to efficiently handle uniforms

int main(int, char**)
{

	// Setup window
	glfwSetErrorCallback(glfw_error_callback);
	if (!glfwInit())
		return 1;

	//Setup window with OpenGL 3.3 Version using Core Profile

	//const char* glsl_version = "#version 130";
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	//Setup frame width + height
	int frameWidth = 1280;
	int frameHeight = 720;

	// Create window with graphics context
	GLFWwindow* window = glfwCreateWindow(frameWidth, frameHeight, "Syncode GUI", NULL, NULL);
	if (window == NULL)
		return 1;
	glfwMakeContextCurrent(window);
	glfwSwapInterval(1); // Enable vsync - limits to screen refresh rate

	//Check for any errors so far
	bool err = glewInit() != GLEW_OK;

	if (err)
	{
		fprintf(stderr, "Failed to initialize OpenGL loader!\n");
		return 1;
	}


	GUIRenderer::GetInstance()->init(frameWidth, frameHeight);

	//GUIRenderer::GetInstance()->setScreenSize(frameWidth, frameHeight);
	Camera::GetInstance()->setPosition(glm::vec3(-frameWidth, -frameHeight, 0.0f));
	Camera::GetInstance()->setZoom(glm::vec3(3.0f));


	glfwSetWindowSizeCallback(window, GUIRenderer::GetInstance()->setScreenSize);
	glfwSetKeyCallback(window, Camera::GetInstance()->key_callback);

	BaseWindow testWindow = BaseWindow("Test", "Perlin-01.png");
	testWindow.addSlider("Test");
	testWindow.addSlider("Test 1");

	BaseWindow testWindow1 = BaseWindow("Test1", "add-01.png",glm::vec2(120.0f,70.0f),glm::vec2(200.0f,0.0f));
	testWindow1.addSlider("Test 3");

	//TextRenderer::GetInstance()->enableBoundingBox();
	// 
	// Main loop
	while (!glfwWindowShouldClose(window))
	{

		glfwWaitEvents();
		//glfwPollEvents();

		std::chrono::high_resolution_clock::time_point t1 = std::chrono::high_resolution_clock::now();

		double xpos, ypos;
		glfwGetCursorPos(window, &xpos, &ypos);

		//Convert screen space to world space coordinates
		glm::vec4 mousePos = glm::inverse(Camera::GetInstance()->getViewMatrix()) * glm::vec4(xpos * 2.0f, ypos * 2.0f, 0.0f, 1.0f);

		testWindow.setPosition(glm::vec2(mousePos.x, mousePos.y));

		GUIRenderer::GetInstance()->update();
		GUIRenderer::GetInstance()->render();

		std::chrono::high_resolution_clock::time_point t2 = std::chrono::high_resolution_clock::now();
		std::chrono::duration<double, std::milli> time_span = t2 - t1;
		//std::cout << time_span.count() << " ms " << 1000.0f/time_span.count() << " fps " << std::endl;

		//Swap forward and backward buffer
		glfwSwapBuffers(window);
	}

	GUIRenderer::GetInstance()->deinit();
	delete GUIRenderer::GetInstance();
	//Cleanup
	glfwDestroyWindow(window);
	glfwTerminate();

	_CrtDumpMemoryLeaks();

	return 0;
}
