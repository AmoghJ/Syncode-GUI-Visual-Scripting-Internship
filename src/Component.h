#pragma once

#include "glm.hpp"
#include <vector>

class Component {
private:

public:
	
	Component();

	glm::vec2 pos;
	glm::vec2 size;
	std::vector<Component*> childComponents;

	virtual void setPosition(glm::vec2 pos);

	void addChildComponent(Component* component);
};
