#pragma once

#include "BezierRenderer.h"
#include "Bezier.h"

BezierRenderer* BezierRenderer::bezierRenderer_ = nullptr;

BezierRenderer* BezierRenderer::GetInstance()
{
	/**
	 * This is a safer way to create an instance. instance = new Singleton is
	 * dangeruous in case two instance threads wants to access at the same time
	 */
	if (bezierRenderer_ == nullptr) {
		bezierRenderer_ = new BezierRenderer();
	}
	return bezierRenderer_;
}

void BezierRenderer::init() {
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	glGenBuffers(1, &vbo);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(float) * bezierVertices.size(), bezierVertices.data(), GL_DYNAMIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, sizeof(GL_FLOAT) * 7, NULL);

	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(GL_FLOAT) * 7, (GLvoid*)(sizeof(GL_FLOAT) * 4));

	ShaderProgramSource source = ParseShader("res/shaders/Bezier.shader");
	bezierShader = CreateShader(source.VertexSource, source.FragmentSource);
}

BezierRenderer::BezierRenderer() {

	
}

void BezierRenderer::render() {

	for (int i = 0; i < bezierCurves.size(); i++) {
		if (bezierCurves.at(i)->update)
			updateBezierCurve(bezierCurves.at(i));
	}

	glBindVertexArray(vao);
	glUseProgram(bezierShader);

	int mvp = glGetUniformLocation(bezierShader, "u_MVP");
	ASSERT(mvp != -1);
	glUniformMatrix4fv(mvp, 1, GL_FALSE, &Camera::GetInstance()->getMVP()[0][0]);
	
	glLineWidth(lineWidth * Camera::GetInstance()->zoom.x);

	int offset = 0;

	for (int i = 0; i < bezierCurves.size(); i++) {

		glDrawArrays(GL_LINE_STRIP, offset, bezierCurves.at(i)->resolution);

		offset += bezierCurves.at(i)->resolution;
	}
}

Bezier* BezierRenderer::addBezierCurve(glm::vec2 v1, glm::vec2 v2, glm::vec2 v3, glm::vec2 v4, glm::vec3 col, int res) {

	Bezier* bezier = new Bezier(v1, v2, v3, v4, col, res + 1);
	bezier->index = bezierCurves.size();
	bezierCurves.push_back(bezier);

	std::vector<float> tempCP;
	tempCP.push_back(v1.x);
	tempCP.push_back(v1.y);
	tempCP.push_back(v2.x);
	tempCP.push_back(v2.y);
	tempCP.push_back(v3.x);
	tempCP.push_back(v3.y);
	tempCP.push_back(v4.x);
	tempCP.push_back(v4.y);

	int c[4];
	int n = 3;
	
	bezierCoefficients(n, c);

	for (float u = 0; u < 1.0f; u += 1.0f/(float)res) {
		float x = 0;
		float y = 0;
		
		for (int k = 0; k < 4; k++) {
			float blend = c[k] * glm::pow(u, k) * glm::pow(1 - u, n - k);
			x += tempCP[k*2 + 0] * blend;
			y += tempCP[k*2 + 1] * blend;
		}

		bezierVertices.push_back(x);
		bezierVertices.push_back(y);
		bezierVertices.push_back(bezier->zDepth);
		bezierVertices.push_back(1.0f);

		bezierVertices.push_back(col.x);
		bezierVertices.push_back(col.y);
		bezierVertices.push_back(col.z);
	}

	//Push last point in twice
	//So that GL_LINES_STRIP doesnt extend to next line

	bezierVertices.push_back(v4.x);
	bezierVertices.push_back(v4.y);
	bezierVertices.push_back(bezier->zDepth);
	bezierVertices.push_back(1.0f);

	bezierVertices.push_back(col.x);
	bezierVertices.push_back(col.y);
	bezierVertices.push_back(col.z);

	glBindVertexArray(vao);
	glBindBuffer(GL_ARRAY_BUFFER,vbo);
	glBufferData(GL_ARRAY_BUFFER, bezierVertices.size() * sizeof(float), bezierVertices.data(), GL_DYNAMIC_DRAW);

	return bezier;
}

void BezierRenderer::updateBezierCurve(Bezier* bezier) {

	int index = bezier->index;
	int offset = 0;

	for (int i = 0; i < index; i++) {
		offset += bezierCurves.at(i)->resolution;
	}
	//bezierCurves.push_back(bezier);

	std::vector<float> tempCP;
	tempCP.push_back(bezier->controlPoints[0].x);
	tempCP.push_back(bezier->controlPoints[0].y);
	tempCP.push_back(bezier->controlPoints[1].x);
	tempCP.push_back(bezier->controlPoints[1].y);
	tempCP.push_back(bezier->controlPoints[2].x);
	tempCP.push_back(bezier->controlPoints[2].y);
	tempCP.push_back(bezier->controlPoints[3].x);
	tempCP.push_back(bezier->controlPoints[3].y);

	int c[4];
	int n = 3;

	bezierCoefficients(n, c);

	int counter = 0;

	for (float u = 0; u < 1.0f; u += 1.0f / ((float)bezier->resolution - 1)) {
		float x = 0;
		float y = 0;

		for (int k = 0; k < 4; k++) {
			float blend = c[k] * glm::pow(u, k) * glm::pow(1 - u, n - k);
			x += tempCP[k * 2 + 0] * blend;
			y += tempCP[k * 2 + 1] * blend;
		}

		bezierVertices[offset + counter * 7 + 0] = x;
		bezierVertices[offset + counter * 7 + 1] = y;
		bezierVertices[offset + counter * 7 + 2] = bezier->zDepth;
		bezierVertices[offset + counter * 7 + 3] = 1.0f;

		bezierVertices[offset + counter * 7 + 4] = bezier->color.x;
		bezierVertices[offset + counter * 7 + 5] = bezier->color.y;
		bezierVertices[offset + counter * 7 + 6] = bezier->color.z;

		counter++;
	}

	//Push last point in twice
	//So that GL_LINES_STRIP doesnt extend to next line

	bezierVertices[offset + counter * 7 + 0] = bezier->controlPoints[3].x;
	bezierVertices[offset + counter * 7 + 1] = bezier->controlPoints[3].y;
	bezierVertices[offset + counter * 7 + 2] = bezier->zDepth;
	bezierVertices[offset + counter * 7 + 3] = 1.0f;

	bezierVertices[offset + counter * 7 + 4] = bezier->color.x;
	bezierVertices[offset + counter * 7 + 5] = bezier->color.y;
	bezierVertices[offset + counter * 7 + 6] = bezier->color.z;

	glBindVertexArray(vao);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferSubData(GL_ARRAY_BUFFER, sizeof(float) * offset * 7, sizeof(float) * 7 * bezier->resolution, &bezierVertices[offset]);

	bezier->update = false;
}

void BezierRenderer::deinit() {

	for (int i = 0; i < bezierCurves.size(); i++) {
		delete bezierCurves.at(i);
	}

	glDeleteVertexArrays(1, &vao);
	glDeleteBuffers(1, &vbo);
	glDeleteProgram(bezierShader);
}

void BezierRenderer::bezierCoefficients(int n, int* c) {
	int k, i;
	for (k = 0;k <= n;k++)
	{
		c[k] = 1;
		for (i = n;i >= k + 1;i--)
			c[k] *= i;
		for (i = n - k;i >= 2;i--)
			c[k] /= i;
	}
}

void BezierRenderer::setLineWidth(float width) {
	lineWidth = width;
}