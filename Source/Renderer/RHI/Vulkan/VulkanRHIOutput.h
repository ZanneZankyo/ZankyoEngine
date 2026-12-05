#pragma once

#include "../RHIOutput.h"

#define WIN32_LEAN_AND_MEAN
#define VK_USE_PLATFORM_WIN32_KHR
#include <windows.h>
#include <vulkan/vulkan_raii.hpp>

class VulkanRHIOutput : public RHIOutput
{
public:
    VulkanRHIOutput();
    
private:
    vk::raii::SurfaceKHR surface = nullptr;
};
