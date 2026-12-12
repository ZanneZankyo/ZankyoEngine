#pragma once

#include "WindowsIncludes.h"

#include "../Application.h"

#undef max
#undef min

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
	void HideCursor() override;
	void ShowCursor() override;
	
	void OpenWindow();
	void ResizeWindow(int width, int height);
	LRESULT ProcessMessages(HWND windowHandle, UINT wmMessageCode, WPARAM wParam, LPARAM lParam);
	HWND GetHWND() const { return WindowHandle;}

private:
	void SetCursorVisible(bool isVisible);

	HWND WindowHandle;
	HDC DisplayDeviceContext;
	RHI* RenderHardwardInterface = nullptr;
	void(* WindowResizeCallback)() = nullptr;
	bool IsCursorVisible = true;
};
