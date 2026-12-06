#pragma once

#ifdef RHI_VULKAN

#include "VulkanIncludes.h"
#include "../RHIGraphicsPipeline.h"

class VulkanGraphicsPipeline : public RHIGraphicsPipeline
{
public:
    explicit VulkanGraphicsPipeline(vk::raii::Pipeline&& pipeline) noexcept
        : GraphicsPipeline(std::move(pipeline))
    {}
    vk::raii::Pipeline& GetGraphicsPipeline() { return GraphicsPipeline; }
private:
    vk::raii::Pipeline GraphicsPipeline;
};

#endif