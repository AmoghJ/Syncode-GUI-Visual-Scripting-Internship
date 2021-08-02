#pragma once

#include "Event.h"
#include "Enum.h"
#include <algorithm> 

using namespace SynGUI;

Event::Event(EventType type) {
	eventType = type;
}

MouseEvent::MouseEvent(EventType type, float _mouseX, float _mouseY, MouseButton _button, float _deltaMouseX, float _deltaMouseY) : Event(type) {
	x = _mouseX;
	y = _mouseY;
	button = _button;
	deltaMouseX = _deltaMouseX;
	deltaMouseY = _deltaMouseY;
}


EventHandler::EventHandler() {

}

void EventHandler::OnMouseDown(MouseEvent* eventArgs) {}
void EventHandler::OnMouseUp(MouseEvent* eventArgs) {}
void EventHandler::OnMouseMove(MouseEvent* eventArgs) {}


EventManager::EventManager() {

}

void EventManager::pollEvents() {

	if (events.size() > 0) {
		for (Event* eve : events) {

			switch (eve->eventType)
			{
			case EventType::MOUSEDOWN:

				if (((MouseEvent*)eve)->button == MouseButton::LEFT)
					leftMouseDown = true;

				break;

			case EventType::MOUSEUP:

				if (((MouseEvent*)eve)->button == MouseButton::LEFT)
					leftMouseDown = false;

				break;

			case EventType::MOUSEMOVE:

				glm::vec4 mousePosGlobal = glm::inverse(Camera::GetInstance()->getViewMatrix())* glm::vec4(((MouseEvent*)eve)->x * 2.0f, ((MouseEvent*)eve)->y * 2.0f, 0.0f, 1.0f);

				deltaMouseXGlobal = mousePosGlobal.x - mouseXGlobal;
				deltaMouseYGlobal = mousePosGlobal.y - mouseYGlobal;

				mouseXGlobal = mousePosGlobal.x;
				mouseYGlobal = mousePosGlobal.y;

				((MouseEvent*)eve)->deltaMouseX = deltaMouseXGlobal;
				((MouseEvent*)eve)->deltaMouseY = deltaMouseYGlobal;
				((MouseEvent*)eve)->x = mouseXGlobal;
				((MouseEvent*)eve)->y = mouseYGlobal;

				break;
			}


			for (EventHandler* obj : listeners) {

				switch (eve->eventType) {
				case EventType::MOUSEDOWN:
					obj->OnMouseDown((MouseEvent*)eve);

					break;
				case EventType::MOUSEUP:
					obj->OnMouseUp((MouseEvent*)eve);

					break;
				case EventType::MOUSEMOVE:
					obj->OnMouseMove((MouseEvent*)eve);

					break;
				}

			}
		}

		for (int i = 0; i < events.size(); i++) {
			delete events.at(i);
		}

		events.clear();
	}
}

void EventManager::addEvent(Event* eve) {
	events.push_back(eve);
}

void EventManager::addListener(EventHandler* listener) {
	listeners.push_back(listener);
}

void EventManager::removeListener(EventHandler* listener) {
	auto it = find(listeners.begin(), listeners.end(), listener);

	if(it != listeners.end())
		listeners.erase(it);
}

EventManager::~EventManager() {

	for (int i = 0; i < events.size(); i++) {
		delete events.at(i);
	}

	events.clear();

	for (int i = 0; i < listeners.size(); i++) {
		delete listeners.at(i);
	}

	listeners.clear();
}