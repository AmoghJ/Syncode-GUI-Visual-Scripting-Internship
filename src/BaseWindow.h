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
#include "Icon.h"
#include "IconRenderer.h"


#include "dllExport.h"

/*The base window class is used to create a base for rendering a component
* It automatically calculates the correct dimensions and layering for the sub graphic
* elements. You can add sliders, change the label and set the position
* and updating the children elements is handled by the class
* 
*/

class BaseWindow : Component {
private:
	Rectangle* backgroundRect;
	Rectangle* topRect;
	TextLabel* titleLabel;
	Icon* icon;

	float currentHeight;

	float layer;

public:

	BaseWindow(const std::string& _title, const std::string& icon, glm::vec2 _size = glm::vec2(120.0f,70.0f), glm::vec2 _pos = glm::vec2(0.0f), glm::vec3 color = glm::vec3(1.0f), float layer = 0.0f);
	~BaseWindow();

	std::string title;
	glm::vec3 color;

	void setPosition(glm::vec2 _pos);

	Slider* addSlider(const std::string& title, float currentValue = 0.0f, float startValue = 0.0f, float endValue = 1.0f);
};



