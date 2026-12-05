#pragma once

#include <Windows.h>

#include "../Application.h"

class WindowsApplication : public Application
{
public:
	WindowsApplication(const std::string& applicationName);
	~WindowsApplication();
	void Run(ApplicationEntryPoint gameEntryPoint) final;
	
	void OpenWindow();
	void ProcessMessages(HWND windowHandle, UINT wmMessageCode, WPARAM wParam, LPARAM lParam);

private:
	HWND WindowHandle;
	HDC DisplayDeviceContext;
};