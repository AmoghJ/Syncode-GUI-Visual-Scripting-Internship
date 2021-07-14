#pragma once

#include "BaseWindow.h"

BaseWindow::BaseWindow(const std::string& _title, const std::string& _icon, glm::vec2 _size, glm::vec2 _pos, glm::vec3 _color) {
	pos = _pos;
	size = _size;
	color = _color;
	title = _title;

	backgroundRect = RectangleRenderer::GetInstance()->addRectangle(pos, size, 3.0f, 3.0f, 3.0f, 3.0f, glm::vec3(115.0f / 255.0f), 0.0f);
	topRect = RectangleRenderer::GetInstance()->addRectangle(pos, glm::vec2(size.x, 4.0f), 3.0f, 3.0f, 0.0f, 0.0f, color, 0.0001f);

	titleLabel = TextRenderer::GetInstance()->addText(title, 0.15f, pos, Pivot::CENTER);
	titleLabel->setBox(glm::vec2(pos.x, 5.0f), glm::vec2(size.x, 14.0f));
	titleLabel->setZDepth(0.0001f);

	icon = IconRenderer::GetInstance()->addIcon(_icon, glm::vec2(pos.x + 3.0f, pos.y + 3.0f), glm::vec2(5.0f), Pivot::TOP_LEFT, 0.0002f);


	currentHeight = 13.0f;

}
void BaseWindow::setPosition(glm::vec2 _pos) {
	Component::setPosition(_pos);
	
	backgroundRect->setPosition(_pos);
	topRect->setPosition(_pos);
	titleLabel->setPosition(glm::vec2(_pos.x,_pos.y+5.0f));
}

void BaseWindow::addSlider(const std::string& title) {
	Slider* slider = new Slider(title, pos + glm::vec2(0.0f, 24.0f), glm::vec2(size.x - 5.0f, 12.0f));
	addChildComponent(slider);

	currentHeight += 25.0f;

	backgroundRect->setSize(glm::vec2(size.x, currentHeight));
}