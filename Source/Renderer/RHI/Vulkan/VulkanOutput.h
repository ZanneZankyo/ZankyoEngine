#pragma once

#ifdef RHI_VULKAN

#include "../RHIOutput.h"
#include "VulkanIncludes.h"

class VulkanOutput : public RHIOutput
{
public:
    VulkanOutput();
    
    void CreateRHIOutput();

private:
    vk::raii::SurfaceKHR surface = nullptr;
};

#endif