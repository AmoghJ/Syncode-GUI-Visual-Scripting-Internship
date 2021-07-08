#pragma once

#include "RenderElement.h"

RenderElement::RenderElement() {

}

void RenderElement::setPosition(glm::vec2 _pos) {
	//TODO: Add pivot functionality
	pos = _pos;

	float width = box.x1 - box.x0;
	float height = box.y1 - box.y0;

	box.x0 = pos.x;
	box.y0 = pos.y;
	box.x1 = pos.x + width;
	box.y1 = pos.y + height;

	update = true;
}

void RenderElement::setZDepth(float _depth) {
	zDepth = _depth;

	update = true;
}