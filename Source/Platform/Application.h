#pragma once
#include <string>

using ApplicationEntryPoint = void(*)();

class Application
{
public:
	Application(const std::string& applicationName);
	virtual ~Application();
	virtual void Run(ApplicationEntryPoint gameEntryPoint) = 0;
	virtual void RunMessagePump() = 0;
	virtual void GetFramebufferSize(int& width, int& height) = 0;
	virtual void SetWindowResizeCallback(void (*callback)()) = 0;
	virtual void HideCursor() = 0;
	virtual void ShowCursor() = 0;
	
	void Close() { IsAppOpen = false; }
	bool IsOpen() const { return IsAppOpen; };

	static Application* GetInstance();

protected:
	std::string ApplicationName;
	int ResolutionX = 1280;
	int ResolutionY = 720;
	int WindowPositionX = 0;
	int WindowPositionY = 0;
	bool IsAppOpen = true;
};