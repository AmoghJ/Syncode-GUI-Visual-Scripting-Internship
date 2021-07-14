#pragma once

#include "glm.hpp"
#include "RenderElement.h"

class BezierRenderer;

class Bezier : public RenderElement {

friend class BezierRenderer;

private:
	int index;

	glm::vec2 controlPoints[4];
	glm::vec3 color;
public:
	Bezier(glm::vec2 v1, glm::vec2 v2, glm::vec2 v3, glm::vec2 v4, glm::vec3 col = glm::vec3(1.0f), int res = 4);

	int resolution;

	void setColor(glm::vec3 col);
	void setControlPoints(glm::vec2 v1, glm::vec2 v2, glm::vec2 v3, glm::vec2 v4);
};