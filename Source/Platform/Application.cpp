#include "Application.h"

namespace
{
	Application* sApplication = nullptr;
}

Application::Application()
{
	if (sApplication == nullptr)
	{
		sApplication = this;
	}
}

Application::~Application()
{
	if (sApplication == this)
	{
		sApplication = nullptr;
	}
}

Application* Application::GetInstance()
{
	return sApplication;
}
