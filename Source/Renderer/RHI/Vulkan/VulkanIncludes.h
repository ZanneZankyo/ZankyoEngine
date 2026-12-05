#pragma once
#include "EngineCore.h"
#if PLATFORM_WINDOWS
    #define VK_USE_PLATFORM_WIN32_KHR
#endif

#include <vulkan/vulkan_raii.hpp>