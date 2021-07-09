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

#include "gtc/random.hpp"

unsigned int fbo;
unsigned int rbo;
unsigned int texture;

//TODO: Add these in a proper class and handle inside it
void window_size_callback(GLFWwindow* window, int width, int height)
{
	Camera::GetInstance()->setWindowSize(glm::vec2(width*2, height*2));

	glDeleteTextures(1, &texture);
	glDeleteRenderbuffers(1, &rbo);

	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width* 2, height * 2, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	unsigned int rbo;
	glGenRenderbuffers(1, &rbo);
	glBindRenderbuffer(GL_RENDERBUFFER, rbo);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width * 2, height * 2);
	//glBindRenderbuffer(GL_RENDERBUFFER, 0);

	glBindFramebuffer(GL_FRAMEBUFFER, fbo);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

int main(int, char**)
{

	// Setup window
	glfwSetErrorCallback(glfw_error_callback);
	if (!glfwInit())
		return 1;

	//Setup window with OpenGL 3.3 Version using Core Profile

	//const char* glsl_version = "#version 130";
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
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

	glfwSetWindowSizeCallback(window, window_size_callback);
	Camera::GetInstance()->setWindowSize(glm::vec2(frameWidth*2, frameHeight*2));

	//Check for any errors so far
	bool err = glewInit() != GLEW_OK;

	if (err)
	{
		fprintf(stderr, "Failed to initialize OpenGL loader!\n");
		return 1;
	}

	glGenFramebuffers(1, &fbo);

	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, frameWidth*2, frameHeight*2, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	
	glGenRenderbuffers(1, &rbo);
	glBindRenderbuffer(GL_RENDERBUFFER, rbo);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, frameWidth*2, frameHeight*2);
	//glBindRenderbuffer(GL_RENDERBUFFER, 0);

	glBindFramebuffer(GL_FRAMEBUFFER, fbo);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	ShaderProgramSource screenSource = ParseShader("res/shaders/Screen.shader");
	unsigned int screenShader = CreateShader(screenSource.VertexSource, screenSource.FragmentSource);

	signed char screenVertices[] = {
		-1.0f,-1.0f,0.0f,0.0f,
		1.0f,1.0f,1.0f,1.0f,
		-1.0f,1.0f,0.0f,1.0f,
		1.0f,1.0f,1.0f,1.0f,
		-1.0f,-1.0f,0.0f,0.0f,
		1.0f,-1.0f,1.0f,0.0f
	};

	unsigned int screenVAO;
	glGenVertexArrays(1, &screenVAO);
	glBindVertexArray(screenVAO);

	unsigned int screenVBO;
	glGenBuffers(1, &screenVBO);
	glBindBuffer(GL_ARRAY_BUFFER, screenVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(signed char) * 4 * 6, screenVertices, GL_STATIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_BYTE, GL_FALSE, sizeof(signed char) * 4, 0);
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_BYTE, GL_FALSE, sizeof(signed char) * 4, (GLvoid*)(sizeof(signed char) * 2));

	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
		ASSERT(0);
	}

	//Enable blending for transparent pixels
	//glEnable(GL_BLEND);
	//glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


	Camera::GetInstance()->setPosition(glm::vec3(-frameWidth, -frameHeight, 0.0f));
	Camera::GetInstance()->setZoom(glm::vec3(3.0f));
	glfwSetKeyCallback(window, Camera::GetInstance()->key_callback);

	TextRenderer::GetInstance()->initializeFont();
	//TextRenderer::GetInstance()->enableBoundingBox();

	RectangleRenderer::GetInstance()->addRectangle(glm::vec2(0.0f), glm::vec2(120.0f, 70.0f), 3.0f, 3.0f, 3.0f, 3.0f, glm::vec3(115.0f / 255.0f), 0.0f);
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

	RectangleRenderer::GetInstance()->addRectangle(glm::vec2(120.0f, 54.0f), glm::vec2(6.0f, 12.0f), 0.0f, 6.0f, 6.0f, 0.0f, glm::vec3(65.0f / 255.0f, 169.0f / 255.0f, 213.0f / 255.0f), 0.0001f);

	Bezier* bezier = BezierRenderer::GetInstance()->addBezierCurve(glm::vec2(0.0f), glm::vec2(20.0f, 20.0f), glm::vec2(80.0f, 20.0f), glm::vec2(100.0f, 0.0f),glm::vec3(1.0f),15);
	bezier->setColor(glm::vec3(65.0f / 255.0f, 169.0f / 255.0f, 213.0f / 255.0f));
	((RenderElement*)bezier)->setZDepth(0.0003f);

	BezierRenderer::GetInstance()->setLineWidth(5.0f);

	float t = 0;
	// Main loop
	while (!glfwWindowShouldClose(window))
	{

		glfwWaitEvents();
		//glfwPollEvents();

		std::chrono::high_resolution_clock::time_point t1 = std::chrono::high_resolution_clock::now();

		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo);
		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
		int width, height;
		glfwGetFramebufferSize(window, &width, &height);
		glViewport(0, 0, width*2, height*2);
		
		glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

		double xpos, ypos;
		glfwGetCursorPos(window, &xpos, &ypos);

		//Convert screen space to world space coordinates
		glm::vec4 mousePos = glm::inverse(Camera::GetInstance()->getViewMatrix())*glm::vec4(xpos*2.0f, ypos*2.0f,0.0f,1.0f);

		//End point follows mouse position
		glm::vec2 v1 = glm::vec2(123.0f,60.0f);
		glm::vec2 v2 = glm::vec2(mousePos.x, mousePos.y);
		glm::vec2 cp1 = glm::vec2(v1.x + (v2.x - v1.x) * 0.4f, v1.y);
		glm::vec2 cp2 = glm::vec2(v2.x - (v2.x - v1.x) * 0.4f, v2.y);

		bezier->setControlPoints(v1,cp1,cp2,v2);

		Camera::GetInstance()->update();
		RectangleRenderer::GetInstance()->render();
		TextRenderer::GetInstance()->render();
		BezierRenderer::GetInstance()->render();

		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
		glDisable(GL_DEPTH_TEST);
		glViewport(0, 0, width, height);
		glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
		glUseProgram(screenShader);
		glBindVertexArray(screenVAO);
		//glActiveTexture(0);
		glBindTexture(GL_TEXTURE_2D, texture);
		glDrawArrays(GL_TRIANGLES, 0, 6);

		std::chrono::high_resolution_clock::time_point t2 = std::chrono::high_resolution_clock::now();
		std::chrono::duration<double, std::milli> time_span = t2 - t1;
		//std::cout << time_span.count() << " ms " << 1000.0f/time_span.count() << " fps " << std::endl;

		//Swap forward and backward buffer
		glfwSwapBuffers(window);

		t += 0.1f;
	}

	RectangleRenderer::GetInstance()->deinit();
	TextRenderer::GetInstance()->deinit();
	BezierRenderer::GetInstance()->deinit();
	
	glDeleteTextures(1, &texture);
	glDeleteBuffers(1, &screenVBO);
	glDeleteVertexArrays(1, &screenVAO);
	glDeleteRenderbuffers(1, &rbo);
	glDeleteProgram(screenShader);
	glDeleteFramebuffers(1, &fbo);

	delete RectangleRenderer::GetInstance();
	delete Camera::GetInstance();
	delete TextRenderer::GetInstance();

	//Cleanup
	glfwDestroyWindow(window);
	glfwTerminate();

	_CrtDumpMemoryLeaks();

	return 0;
}
