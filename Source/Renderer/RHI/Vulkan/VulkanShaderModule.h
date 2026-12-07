#pragma once

#ifdef RHI_VULKAN

#include "VulkanIncludes.h"
#include "../RHIShaderModule.h"

class VulkanShaderModule : public RHIShaderModule
{
public:
    VulkanShaderModule(const vk::raii::Device& device, const vk::ShaderModuleCreateInfo& createInfo)
        : ShaderModule(device, createInfo)
    {}
    
protected:
    vk::raii::ShaderModule ShaderModule;
};

class VulkanVertexShaderShaderModule : public VulkanShaderModule
{
public:
    VulkanVertexShaderShaderModule(const vk::raii::Device& device, const vk::ShaderModuleCreateInfo& createInfo)
        : VulkanShaderModule(device, createInfo)
    {}
    
    vk::PipelineShaderStageCreateInfo GetShaderStageCreateInfo(const char* shaderEntryPoint = "MainVS") const
    {
        vk::PipelineShaderStageCreateInfo vertexShaderStageInfo{
            .stage = vk::ShaderStageFlagBits::eVertex,
            .module = ShaderModule,
            .pName = shaderEntryPoint
        };
        return vertexShaderStageInfo;
    }
};

class VulkanPixelShaderShaderModule : public VulkanShaderModule
{
public:
    VulkanPixelShaderShaderModule(const vk::raii::Device& device, const vk::ShaderModuleCreateInfo& createInfo)
        : VulkanShaderModule(device, createInfo)
    {}
    
    vk::PipelineShaderStageCreateInfo GetShaderStageCreateInfo(const char* shaderEntryPoint = "MainPS") const
    {
        vk::PipelineShaderStageCreateInfo vertexShaderStageInfo{
            .stage = vk::ShaderStageFlagBits::eFragment,
            .module = ShaderModule,
            .pName = shaderEntryPoint
        };
        return vertexShaderStageInfo;
    }
};

class VulkanComputeShaderShaderModule : public VulkanShaderModule
{
public:
    VulkanComputeShaderShaderModule(const vk::raii::Device& device, const vk::ShaderModuleCreateInfo& createInfo)
        : VulkanShaderModule(device, createInfo)
    {}
    
    vk::PipelineShaderStageCreateInfo GetShaderStageCreateInfo(const char* shaderEntryPoint = "MainCS") const
    {
        vk::PipelineShaderStageCreateInfo vertexShaderStageInfo{
            .stage = vk::ShaderStageFlagBits::eCompute,
            .module = ShaderModule,
            .pName = shaderEntryPoint
        };
        return vertexShaderStageInfo;
    }
};

#endif