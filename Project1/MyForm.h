#pragma once
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <tchar.h>

#include <string>
#include "GL/glew.h"
#include "GL/wglew.h"
#include "GL/wglext.h"

class GuiContext {
public:
	GuiContext();
	int createContext(HINSTANCE* hInstance, HWND* windowHandle);
};

namespace CLR {

	public ref class ManagedContext {
	private:
		//GuiContext* mc;
	public:
		ManagedContext();
		~ManagedContext();

		void doSomething();
		//int createContext(System::IntPtr hInstance, System::IntPtr windowHandle);
	};
}