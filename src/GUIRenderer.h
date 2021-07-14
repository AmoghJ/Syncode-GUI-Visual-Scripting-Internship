#pragma once

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "Camera.h"
#include "Shaders.h"
#include "TextRenderer.h"
#include "BezierRenderer.h"
#include "RectangleRenderer.h"
#include "IconRenderer.h"

class GUIRenderer {
protected:

	static GUIRenderer* guiRenderer_;

	GUIRenderer();

	unsigned int screenTexture;
	unsigned int renderBufferObject;
	unsigned int frameBufferObject;

	unsigned int screenVAO;
	unsigned int screenVBO;

	unsigned int screenShader;

public:

	GUIRenderer(GUIRenderer& other) = delete;
	/**
	 * Singletons should not be assignable.
	 */
	void operator=(const GUIRenderer&) = delete;
	/**
	 * This is the static method that controls the access to the singleton
	 * instance. On the first run, it creates a singleton object and places it
	 * into the static field. On subsequent runs, it returns the client existing
	 * object stored in the static field.
	 */

	static GUIRenderer* GetInstance();

	int frameWidth;
	int frameHeight;

	void init(int width, int height);
	void deinit();
	void render();
	void update();

	static void setScreenSize(GLFWwindow* window, int width, int height);

};