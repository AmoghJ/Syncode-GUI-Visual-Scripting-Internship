#pragma once

#include "RenderElement.h"
#include "IconRenderer.h"

class Icon : public RenderElement {
	friend class IconRenderer;

private:
	int index;

	std::string iconName;

	Icon(const std::string& iconName, glm::vec2 pos, glm::vec2 size, Pivot pivot, float zDepth);
};