#pragma once

#include "glm.hpp"
#include <string>
#include "RenderElement.h"

class TextRenderer;

class TextLabel : public RenderElement {
	friend class TextRenderer;

private:

	int index;

	std::string text;
	std::string updatedText;
	float fontSize;

public:

	TextLabel(const std::string& _text, float fontSize, glm::vec2 pos = glm::vec2(0.0f,0.0f), Pivot pivot = Pivot::BOTTOM_LEFT, float zDepth = 0.0f);


	//Calculates font size based on bounding box given
	void wrapHorizontalInBoundingBox();
	void setHorizontalWidth(float width);
	float getTotalWidth();

	void updateText(const std::string& text);
	void setFontSize(float fontSize);

	void setPosition(glm::vec2 _pos);
	void translate(glm::vec2 translate);
};