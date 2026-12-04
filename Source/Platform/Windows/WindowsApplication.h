#pragma once

#include "../Application.h"

class WindowsApplication : public Application
{
public:
	virtual void Run(ApplicationEntryPoint gameEntryPoint) final;
};