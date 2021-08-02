#pragma once

#include <vector>
#include "Enum.h"

namespace SynGUI {

	class Event {
	public:
		Event(EventType type);
		EventType eventType;
	};

	class MouseEvent : public Event {
	public:
		MouseEvent(EventType type, float mouseX, float mouseY, MouseButton button);

		float x;
		float y;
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
	};
}
