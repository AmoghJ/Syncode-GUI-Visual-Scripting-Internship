#pragma once

#include "Component.h"
#include <iostream>

Component::Component(){

}

void Component::setPosition(glm::vec2 _pos) {
	pos = _pos;
	
	//glm::vec2 translate = _pos - pos;

	for (int i = 0; i < childComponents.size(); i++) {
		childComponents.at(i)->setPosition(_pos);
	}
}

void Component::addChildComponent(Component* comp) {

	childComponents.push_back(comp);
}