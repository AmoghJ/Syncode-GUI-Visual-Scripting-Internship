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

#include "GUIRenderer.h"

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

	BaseWindow testWindow = BaseWindow("Test",glm::vec2(50.0f,50.0f),glm::vec2(0.0f),glm::vec3(1.0f,0.0f,0.0f));
	//testWindow.addSlider("Test");

	/*RectangleRenderer::GetInstance()->addRectangle(glm::vec2(0.0f), glm::vec2(120.0f, 70.0f), 3.0f, 3.0f, 3.0f, 3.0f, glm::vec3(115.0f / 255.0f), 0.0f);
	RectangleRenderer::GetInstance()->addRectangle(glm::vec2(0.0f), glm::vec2(120.0f, 4.0f), 3.0f, 3.0f, 0.0f, 0.0f, glm::vec3(232.0f / 255.0f, 93.0f / 255.0f, 77.0f / 255.0f), 0.0001f);

	TextLabel* label = TextRenderer::GetInstance()->addText("Add", 0.15f, glm::vec2(0.0f, 0.0f), Pivot::CENTER);
	((RenderElement*)label)->setBox(glm::vec2(0.0f, 5.0f), glm::vec2(120.0f, 14.0f));
	((RenderElement*)label)->setZDepth(0.0001f);


	RectangleRenderer::GetInstance()->addRectangle(glm::vec2(0.0f, 24.0f), glm::vec2(115.0f, 12.0f), 0.0f, 2.0f, 0.0f, 0.0f, glm::vec3(51.0f / 255.0f), 0.0001f);
	RectangleRenderer::GetInstance()->addRectangle(glm::vec2(-6.0f, 24.0f), glm::vec2(6.0f, 12.0f), 6.0f, 0.0f, 0.0f, 6.0f, glm::vec3(65.0f / 255.0f, 169.0f / 255.0f, 213.0f / 255.0f), 0.0001f);
	RectangleRenderer::GetInstance()->addRectangle(glm::vec2(0.0f, 24.0f), glm::vec2(50.5f, 12.0f), 0.0f, 0.0f, 0.0f, 0.0f, glm::vec3(65.0f / 255.0f, 169.0f / 255.0f, 213.0f / 255.0f), 0.0002f);

	label = TextRenderer::GetInstance()->addText("Value 1", 0.11f, glm::vec2(0.0f, 0.0f));
	((RenderElement*)label)->setBox(glm::vec2(3.0f, 27.0f), glm::vec2(50.0f, 33.0f));
	((RenderElement*)label)->setZDepth(0.0003f);

	label = TextRenderer::GetInstance()->addText("0.489", 0.11f, glm::vec2(0.0f, 0.0f), Pivot::BOTTOM_RIGHT);
	((RenderElement*)label)->setBox(glm::vec2(50.0f, 27.0f), glm::vec2(113.0f, 33.0f));
	((RenderElement*)label)->setZDepth(0.0003f);

	RectangleRenderer::GetInstance()->addRectangle(glm::vec2(0.0f, 38.0f), glm::vec2(115.0f, 12.0f), 0.0f, 0.0f, 2.0f, 0.0f, glm::vec3(51.0f / 255.0f), 0.0001f);
	RectangleRenderer::GetInstance()->addRectangle(glm::vec2(-6.0f, 38.0f), glm::vec2(6.0f, 12.0f), 6.0f, 0.0f, 0.0f, 6.0f, glm::vec3(65.0f / 255.0f, 169.0f / 255.0f, 213.0f / 255.0f), 0.0001f);

	label = TextRenderer::GetInstance()->addText("Value 2", 0.11f, glm::vec2(0.0f, 0.0f));
	((RenderElement*)label)->setBox(glm::vec2(3.0f, 41.0f), glm::vec2(50.0f, 47.0f));
	((RenderElement*)label)->setZDepth(0.0002f);

	label = TextRenderer::GetInstance()->addText("0.0", 0.11f, glm::vec2(0.0f, 0.0f), Pivot::BOTTOM_RIGHT);
	((RenderElement*)label)->setBox(glm::vec2(50.0f, 41.0f), glm::vec2(113.0f, 47.0f));
	((RenderElement*)label)->setZDepth(0.0003f);

	label = TextRenderer::GetInstance()->addText("Sum", 0.11f, glm::vec2(0.0f, 0.0f), Pivot::BOTTOM_RIGHT);
	((RenderElement*)label)->setBox(glm::vec2(50.0f, 56.0f), glm::vec2(119.0f, 62.0f));
	((RenderElement*)label)->setZDepth(0.0002f);

	RectangleRenderer::GetInstance()->addRectangle(glm::vec2(120.0f, 54.0f), glm::vec2(6.0f, 12.0f), 0.0f, 6.0f, 6.0f, 0.0f, glm::vec3(65.0f / 255.0f, 169.0f / 255.0f, 213.0f / 255.0f), 0.0001f);*/

	Bezier* bezier3 = BezierRenderer::GetInstance()->addBezierCurve(glm::vec2(0.0f, 0.0f), glm::vec2(-20.0f, 20.0f), glm::vec2(-80.0f, 20.0f), glm::vec2(-100.0f, 0.0f), glm::vec3(1.0f), 20);
	bezier3->setColor(glm::vec3(0.0f,0.0f,1.0f));
	bezier3->setZDepth(0.0005f);

	Bezier* bezier2 = BezierRenderer::GetInstance()->addBezierCurve(glm::vec2(0.0f), glm::vec2(20.0f, 20.0f), glm::vec2(80.0f, 20.0f), glm::vec2(100.0f, 0.0f), glm::vec3(1.0f), 20);
	bezier2->setColor(glm::vec3(1.0f, 0.0f, 0.0f));
	bezier2->setZDepth(0.0005f);

	Bezier* bezier1 = BezierRenderer::GetInstance()->addBezierCurve(glm::vec2(0.0f, 0.0f), glm::vec2(-20.0f, 20.0f), glm::vec2(-80.0f, 20.0f), glm::vec2(-100.0f, 0.0f), glm::vec3(1.0f), 20);
	bezier1->setColor(glm::vec3(65.0f / 255.0f, 169.0f / 255.0f, 213.0f / 255.0f));
	bezier1->setZDepth(0.0005f);
	//BezierRenderer::GetInstance()->setLineWidth(5.0f);
	
	//TextRenderer::GetInstance()->enableBoundingBox();


	// Main loop
	while (!glfwWindowShouldClose(window))
	{

		glfwWaitEvents();
		//glfwPollEvents();

		std::chrono::high_resolution_clock::time_point t1 = std::chrono::high_resolution_clock::now();

		double xpos, ypos;
		glfwGetCursorPos(window, &xpos, &ypos);

		//Convert screen space to world space coordinates
		glm::vec4 mousePos = glm::inverse(Camera::GetInstance()->getViewMatrix())*glm::vec4(xpos*2.0f, ypos*2.0f,0.0f,1.0f);

		glm::vec2 v1 = glm::vec2(123.0f, 60.0f);
		glm::vec2 v2 = glm::vec2(mousePos.x, mousePos.y);
		glm::vec2 cp1 = glm::vec2(v1.x + glm::abs((v2.x - v1.x)) * 0.6f, v1.y);
		glm::vec2 cp2 = glm::vec2(v2.x - glm::abs((v2.x - v1.x)) * 0.6f, v2.y);
		bezier1->setControlPoints(v1, cp1, cp2, v2);

		v1 = glm::vec2(80.0f, 80.0f);
		cp1 = glm::vec2(v1.x + glm::abs((v2.x - v1.x)) * 0.6f, v1.y);
		cp2 = glm::vec2(v2.x - glm::abs((v2.x - v1.x)) * 0.6f, v2.y);
		bezier2->setControlPoints(v1, cp1, cp2, v2);

		//testWindow.setPosition(glm::vec2(mousePos.x, mousePos.y));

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
