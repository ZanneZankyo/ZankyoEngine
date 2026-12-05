#include "Application.h"

namespace
{
	Application* sApplication = nullptr;
}

Application::Application(const std::string& applicationName)
	: ApplicationName(applicationName)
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
