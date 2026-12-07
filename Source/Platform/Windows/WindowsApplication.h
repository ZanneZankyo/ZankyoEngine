#pragma once

#include "WindowsIncludes.h"

#include "../Application.h"

class RHI;

class WindowsApplication final : public Application
{
public:
	WindowsApplication(const std::string& applicationName);
	~WindowsApplication() override;
	void Run(ApplicationEntryPoint gameEntryPoint) override;
	void GetFramebufferSize(int& width, int& height) override;
	void RunMessagePump() override;
	void SetWindowResizeCallback(void(* callback)()) override;
	
	void OpenWindow();
	void ResizeWindow(int width, int height);
	void ProcessMessages(HWND windowHandle, UINT wmMessageCode, WPARAM wParam, LPARAM lParam);
	HWND GetHWND() const { return WindowHandle;};
	void Close();

private:
	HWND WindowHandle;
	HDC DisplayDeviceContext;
	RHI* RenderHardwardInterface = nullptr;
	void(* WindowResizeCallback)() = nullptr;
};
