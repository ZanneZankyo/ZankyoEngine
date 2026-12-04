#pragma once

using ApplicationEntryPoint = void(*)();

class Application
{
public:
	Application();
	~Application();
	virtual void Run(ApplicationEntryPoint gameEntryPoint) = 0;
	virtual void CreateWindow() = 0;

	static Application* GetInstance();

private:
	int ResolutionX = 1280;
	int ResolutionY = 720;
};