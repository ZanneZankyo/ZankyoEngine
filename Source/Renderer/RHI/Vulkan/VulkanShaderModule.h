#pragma once

#include "VulkanIncludes.h"
#include "../RHIShaderModule.h"

class VulkanShaderModule : public RHIShaderModule
{
public:
    VulkanShaderModule(const vk::raii::Device& device, const vk::ShaderModuleCreateInfo& createInfo)
        : ShaderModule(device, createInfo)
    {}
    
private:
    vk::raii::ShaderModule ShaderModule;
};
