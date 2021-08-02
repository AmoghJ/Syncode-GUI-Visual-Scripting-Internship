#pragma once

#include "Event.h"
#include "Enum.h"

using namespace SynGUI;

Event::Event(EventType type) {
	eventType = type;
}

MouseEvent::MouseEvent(EventType type, float _mouseX, float _mouseY, MouseButton _button) : Event(type) {
	x = _mouseX;
	y = _mouseY;
	button = _button;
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