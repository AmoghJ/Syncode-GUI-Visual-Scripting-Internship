#pragma once

#include <vector>
#include "Enum.h"
#include "Component.h"
#include "Camera.h"

namespace SynGUI {

	class Event {
	public:
		Event(EventType type);
		EventType eventType;
	};

	class MouseEvent : public Event {
	public:
		MouseEvent(EventType type, float mouseX, float mouseY, MouseButton button, float _deltaMouseX = 0, float _deltaMouseY = 0);

		float x;
		float y;
		float deltaMouseX;
		float deltaMouseY;
		MouseButton button;
	};

	class EventHandler {
	public:
		EventHandler();

		virtual void OnMouseDown(MouseEvent* eventArgs);
		virtual void OnMouseUp(MouseEvent* eventArgs);
		virtual void OnMouseMove(MouseEvent* eventArgs);
	};


	class EventManager {
	private:
		std::vector<EventHandler*> listeners;
		std::vector<Event*> events;

	public:
		EventManager();
		~EventManager();
		void pollEvents();
		void addEvent(Event* eve);
		void addListener(EventHandler* listener);
		void removeListener(EventHandler* listener);

		bool leftMouseDown = false;
		float mouseXGlobal = 0;
		float mouseYGlobal = 0;

		float deltaMouseXGlobal = 0;
		float deltaMouseYGlobal = 0;
	};
}
