#pragma once

#include "glm.hpp"
#include <vector>

class Component {
private:

public:
	
	Component();
	~Component();

	glm::vec2 pos;
	glm::vec2 size;
	std::vector<Component*> childComponents;

	virtual void setPosition(glm::vec2 pos);
	virtual void translate(glm::vec2 translate);

	void addChildComponent(Component* component);
};
