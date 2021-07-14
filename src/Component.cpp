#pragma once

#include "Component.h"
#include <iostream>

Component::Component(){

}

void Component::setPosition(glm::vec2 _pos) {
	pos = _pos;

	for (int i = 0; i < childComponents.size(); i++) {
		childComponents.at(i)->setPosition(pos);
	}
}

void Component::translate(glm::vec2 _translate) {
	pos += _translate;

	for (int i = 0; i < childComponents.size(); i++) {
		childComponents.at(i)->translate(_translate);
	}
}

void Component::addChildComponent(Component* comp) {

	childComponents.push_back(comp);
}

Component::~Component() {

	for (int i = 0; i < childComponents.size(); i++) {
		delete childComponents.at(i);
	}
}