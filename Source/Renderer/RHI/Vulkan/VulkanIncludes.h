#pragma once
#include "EngineCore.h"

#ifdef RHI_VULKAN

#if PLATFORM_WINDOWS
    #define VK_USE_PLATFORM_WIN32_KHR
#endif

#include <vulkan/vulkan_raii.hpp>

#endif