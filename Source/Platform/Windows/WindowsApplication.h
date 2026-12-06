#pragma once

#include "WindowsIncludes.h"

#include "../Application.h"

class RHI;

class WindowsApplication : public Application
{
public:
	WindowsApplication(const std::string& applicationName);
	~WindowsApplication() override;
	void Run(ApplicationEntryPoint gameEntryPoint) final;
	void GetFramebufferSize(int& width, int& height) final;
	
	void OpenWindow();
	void ProcessMessages(HWND windowHandle, UINT wmMessageCode, WPARAM wParam, LPARAM lParam);
	HWND GetHWND() const { return WindowHandle;};

private:
	HWND WindowHandle;
	HDC DisplayDeviceContext;
	RHI* RenderHardwardInterface = nullptr;
};
