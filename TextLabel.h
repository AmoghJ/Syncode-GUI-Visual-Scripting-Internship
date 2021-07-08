#pragma once

#include "glm.hpp"
#include <string>
#include "Enum.h"

class TextRenderer;

class TextLabel {
	friend class TextRenderer;

	int index;
	bool update = false;

public:

	TextLabel(const std::string& _text, float fontSize, BoundingBox bbox, glm::vec2 pos = glm::vec2(0.0f,0.0f), Pivot pivot = Pivot::BOTTOM_LEFT, float zDepth = 0.0f);

	glm::vec2 pos;
	std::string text;
	Pivot pivot;
	float zDepth;
	BoundingBox box;
	float fontSize;

	//Calculates font size based on bounding box given
	void wrapHorizontalInBoundingBox();
};