#pragma once

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <tchar.h>
#include <thread>

#include <string>
#include "GL/glew.h"
#include "GL/wglew.h"
#include "GL/wglext.h"

using namespace System;
using namespace System::Windows::Forms;

class GuiContext {
private:
	std::thread glThread;
	HDC DC;
	HGLRC RC;
	bool loopFlag;
public:
	GuiContext();
	int createContext(HWND windowHandle);
	void runThread();
};


namespace GUICLR {
	public ref class ManagedContext
	{
	private:
		GuiContext* mc;
	public:
		ManagedContext();
		~ManagedContext();

		void createContext(IntPtr hInstance, IntPtr hwnd);

		// TODO: Add your methods for this class here.
	};
}


#include "GuiBase.h"

[STAThreadAttribute]

LRESULT CALLBACK window_procedure(HWND, UINT, WPARAM, LPARAM);


std::string name = "Syncode GUI";

/* quit flag is here to prevent
   quitting when recreating the window (see the window_procedure function) */

bool quit = false;

GUICLR::ManagedContext::ManagedContext() {
	mc = new GuiContext();
}

GUICLR::ManagedContext::~ManagedContext() {
	delete mc;
}

void  GUICLR::ManagedContext::createContext(IntPtr hInstance, IntPtr windowHandle) {
  mc->createContext(reinterpret_cast<HWND>(windowHandle.ToPointer()));
}


GuiContext::GuiContext() {

}

int GuiContext::createContext(HWND windowHandle) {

	HINSTANCE hInstance = GetModuleHandle(NULL);

	WNDCLASSEX wcex;
	ZeroMemory(&wcex, sizeof(wcex));
	wcex.cbSize = sizeof(wcex);
	wcex.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	wcex.lpfnWndProc = window_procedure;
	wcex.hInstance = hInstance;
	wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
	wcex.lpszClassName = L"Core";

	LPTSTR windowClass = MAKEINTATOM(RegisterClassEx(&wcex));

	if (windowClass == 0) {
		OutputDebugString(L"registerClass() failed.");
		return 1;
	}

	// create temporary window

	HWND fakeWND = CreateWindow(
		windowClass, L"Fake Window",
		WS_CAPTION | WS_SYSMENU | WS_CLIPSIBLINGS | WS_CLIPCHILDREN,
		0, 0,						// position x, y
		1, 1,						// width, height
		NULL, NULL,					// parent window, menu
		hInstance, NULL);			// instance, param

	HDC fakeDC = GetDC(fakeWND);	// Device Context

	PIXELFORMATDESCRIPTOR fakePFD;
	ZeroMemory(&fakePFD, sizeof(fakePFD));
	fakePFD.nSize = sizeof(fakePFD);
	fakePFD.nVersion = 1;
	fakePFD.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	fakePFD.iPixelType = PFD_TYPE_RGBA;
	fakePFD.cColorBits = 32;
	fakePFD.cAlphaBits = 8;
	fakePFD.cDepthBits = 24;

	const int fakePFDID = ChoosePixelFormat(fakeDC, &fakePFD);
	if (fakePFDID == 0) {
		OutputDebugString(L"ChoosePixelFormat() failed.");
		return 1;
	}

	if (SetPixelFormat(fakeDC, fakePFDID, &fakePFD) == false) {
		OutputDebugString(L"SetPixelFormat() failed.");
		return 1;
	}

	HGLRC fakeRC = wglCreateContext(fakeDC);	// Rendering Contex

	if (fakeRC == 0) {
		OutputDebugString(L"wglCreateContext() failed.");
		return 1;
	}

	if (wglMakeCurrent(fakeDC, fakeRC) == false) {
		OutputDebugString(L"wglMakeCurrent() failed.");
		return 1;
	}

	// get pointers to functions (or init opengl loader here)

	GLenum err = glewInit();

	if (GLEW_OK != err)
	{
		/* Problem: glewInit failed, something is seriously wrong. */
		OutputDebugString(L"glewInit() failed.");
	}


	// create a new window and context

	HWND WND = CreateWindow(
		windowClass, std::wstring(name.begin(), name.end()).c_str(),	// class name, window name
		WS_CAPTION | WS_SYSMENU | WS_CLIPSIBLINGS | WS_CLIPCHILDREN,							// styles
		0, 0,		// posx, posy. If x is set to CW_USEDEFAULT y is ignored
		800, 600,	// width, height
		NULL, NULL,						// parent window, menu
		hInstance, NULL);				// instance, param*/

	DC = GetDC(WND);

	const int pixelAttribs[] = {
		WGL_DRAW_TO_WINDOW_ARB, GL_TRUE,
		WGL_SUPPORT_OPENGL_ARB, GL_TRUE,
		WGL_DOUBLE_BUFFER_ARB, GL_TRUE,
		WGL_PIXEL_TYPE_ARB, WGL_TYPE_RGBA_ARB,
		WGL_ACCELERATION_ARB, WGL_FULL_ACCELERATION_ARB,
		WGL_COLOR_BITS_ARB, 32,
		WGL_ALPHA_BITS_ARB, 8,
		WGL_DEPTH_BITS_ARB, 24,
		WGL_STENCIL_BITS_ARB, 8,
		WGL_SAMPLE_BUFFERS_ARB, GL_TRUE,
		WGL_SAMPLES_ARB, 4,
		0
	};

	int pixelFormatID; UINT numFormats;
	const bool status = wglChoosePixelFormatARB(DC, pixelAttribs, NULL, 1, &pixelFormatID, &numFormats);

	if (status == false || numFormats == 0) {
		OutputDebugString(L"wglChoosePixelFormatARB() failed.");
		return 1;
	}

	PIXELFORMATDESCRIPTOR PFD;
	DescribePixelFormat(DC, pixelFormatID, sizeof(PFD), &PFD);
	SetPixelFormat(DC, pixelFormatID, &PFD);

	const int major_min = 4, minor_min = 3;
	const int contextAttribs[] = {
		WGL_CONTEXT_MAJOR_VERSION_ARB, major_min,
		WGL_CONTEXT_MINOR_VERSION_ARB, minor_min,
		WGL_CONTEXT_PROFILE_MASK_ARB, WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
		//		WGL_CONTEXT_FLAGS_ARB, WGL_CONTEXT_DEBUG_BIT_ARB,
				0
	};


	RC = wglCreateContextAttribsARB(DC, 0, contextAttribs);
	if (RC == NULL) {
		OutputDebugString(L"wglCreateContextAttribsARB() failed.");
		return 1;
	}

	// delete temporary context and window

	wglMakeCurrent(NULL, NULL);
	wglDeleteContext(fakeRC);
	ReleaseDC(fakeWND, fakeDC);
	DestroyWindow(fakeWND);
	if (!wglMakeCurrent(DC, RC)) {
		OutputDebugString(L"wglMakeCurrent() failed.");
		return 1;
	}

	// init opengl loader here (extra safe version)

	err = glewInit();

	if (GLEW_OK != err)
	{
		/* Problem: glewInit failed, something is seriously wrong. */
		OutputDebugString(L"glewInit() failed.");
	}

	std::string openglVersion = (const char*)glGetString(GL_VERSION);
	std::string messageString = "Loaded: " + openglVersion + "\n";
	std::wstring str = std::wstring(messageString.begin(), messageString.end());
	LPCWSTR out = str.c_str();
	OutputDebugString(out);

	//SetWindowText(WND, reinterpret_cast<LPCSTR>(glGetString(GL_VERSION)));
	ShowWindow(WND, SW_SHOW);


	loopFlag = true;
	glThread = std::thread(&GuiContext::runThread, this);

	MSG msg;

	while (true) {
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
			if (msg.message == WM_QUIT) {
				loopFlag = false;
				break;
			}

			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}
	
	/* ********** */

	return 0;
}

void GuiContext::runThread() {
	
	if (!wglMakeCurrent(DC, RC)) {
		OutputDebugString(L"wglMakeCurrent() failed.");
	}

	SynGUI::GuiBase* gui = new SynGUI::GuiBase(800, 600);

	while (loopFlag) {

		std::this_thread::sleep_for(std::chrono::milliseconds(1));

		gui->update();
		gui->render();

		SwapBuffers(DC);
	}

	gui->stopGui();
	delete gui;
}

// Procedure that processes window events
LRESULT CALLBACK window_procedure(HWND window_handle, UINT message, WPARAM param_w, LPARAM param_l)
{
	/* When destroying the dummy window, WM_DESTROY message is going to be sent,
	   but we don't want to quit the application then, and that is controlled by
	   the quit flag. */

	switch (message) {
	case WM_DESTROY:
		if (!quit) quit = true;
		else PostQuitMessage(0);
		return 0;
	}

	return DefWindowProc(window_handle, message, param_w, param_l);
}

