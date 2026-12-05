#pragma once

#include "../RHIOutput.h"

#define VK_USE_PLATFORM_WIN32_KHR
#include <vulkan/vulkan_raii.hpp>

class VulkanOutput : public RHIOutput
{
public:
    VulkanOutput();
    
    void CreateRHIOutput();

private:
    vk::raii::SurfaceKHR surface = nullptr;
};
