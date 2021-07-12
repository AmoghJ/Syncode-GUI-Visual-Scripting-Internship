#pragma once

#include "Component.h"
#include "RectangleRenderer.h"
#include "Rectangle.h"
#include "TextLabel.h"
#include "TextRenderer.h"
#include "RenderElement.h"
#include <string>
#include "glm.hpp"
#include "Slider.h"

class BaseWindow : Component {
private:
	Rectangle* backgroundRect;
	Rectangle* topRect;
	TextLabel* titleLabel;

	float currentHeight;

public:

	BaseWindow(const std::string& _title, glm::vec2 _size = glm::vec2(120.0f,70.0f), glm::vec2 _pos = glm::vec2(0.0f), glm::vec3 color = glm::vec3(1.0f));

	std::string title;
	glm::vec3 color;

	void setPosition(glm::vec2 _pos);

	void addSlider(const std::string& title);
};
