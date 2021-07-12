#pragma once

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "Shaders.h"
#include "Camera.h"

#include "glm.hpp"
#include <vector>

class Bezier;

class BezierRenderer {
protected:

	static BezierRenderer* bezierRenderer_;

	void bezierCoefficients(int n, int* c);

	BezierRenderer();

public:
	
	BezierRenderer(BezierRenderer& other) = delete;
	/**
	 * Singletons should not be assignable.
	 */
	void operator=(const BezierRenderer&) = delete;
	/**
	 * This is the static method that controls the access to the singleton
	 * instance. On the first run, it creates a singleton object and places it
	 * into the static field. On subsequent runs, it returns the client existing
	 * object stored in the static field.
	 */

	unsigned int vao;
	unsigned int vbo;
	unsigned int bezierShader;

	unsigned int expBezierShader;
	unsigned int expSSBO;
	std::vector<glm::vec4> expArray;
	unsigned int expVAO;

	float lineWidth = 1.0f;

	static BezierRenderer* GetInstance();

	std::vector<Bezier*> bezierCurves;
	std::vector<float> bezierVertices;

	Bezier* addBezierCurve(glm::vec2 v1, glm::vec2 v2, glm::vec2 v3, glm::vec2 v4, glm::vec3 col = glm::vec3(1.0f), int res = 4);
	void updateBezierCurve(Bezier* bezier);

	void setLineWidth(float width);

	void init();
	void render();
	void deinit();
};