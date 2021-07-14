#pragma once

#include "Component.h"
#include <string>
#include "RectangleRenderer.h"
#include "Rectangle.h"
#include "TextLabel.h"
#include "TextRenderer.h"
#include "RenderElement.h"
#include "glm.hpp"

#include "Helper.h"

class Slider : public Component {

	Rectangle* baseRectangle;
	Rectangle* inputNode;
	Rectangle* slideRectangle;

	TextLabel* valueLabel;
	TextLabel* titleLabel;

public:

	Slider(const std::string& label, glm::vec2 _pos, glm::vec2 size, float startValue = 0.0f, float layer = 0.0f);

	void setPosition(glm::vec2 _pos);
	void translate(glm::vec2 translate);
	void setValue(float value);

	std::string label;

	float value;
};
