#pragma once

#include "glm.hpp"
#include "Enum.h"

class RenderElement {
protected:

	bool update = false;
	glm::vec2 pos;
	Pivot pivot;
	BoundingBox box;
	float zDepth;

public:
	RenderElement();

	void setPosition(glm::vec2 pos);
	void translate(glm::vec2 translate);
	void setZDepth(float depth);

	void setBox(glm::vec2 c1, glm::vec2 c2);

	//TODO: Add set Size
};