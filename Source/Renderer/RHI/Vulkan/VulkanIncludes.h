#pragma once
#include "EngineCore.h"

#ifdef RHI_VULKAN

#if PLATFORM_WINDOWS
    #define VK_USE_PLATFORM_WIN32_KHR
#endif

#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan_raii.hpp>

#undef CreateSemaphore
#undef max
#undef min

#endif