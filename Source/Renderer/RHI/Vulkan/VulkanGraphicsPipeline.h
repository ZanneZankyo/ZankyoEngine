#pragma once

#ifdef RHI_VULKAN

#include "VulkanIncludes.h"
#include "../RHIGraphicsPipeline.h"

class VulkanGraphicsPipeline : public RHIGraphicsPipeline
{
public:
    struct States
    {
        RHIBlendStates Blend;
        RHIDepthStates Depth;
        RHIStencilState Stencil;
        bool UseDynamicDepthStencilStates;
        bool UseDynamicBlendStates;

        bool operator==(const States&) const = default;
    };

    VulkanGraphicsPipeline(vk::raii::Pipeline&& pipeline, const States& states) noexcept
        : GraphicsPipeline(std::move(pipeline)), PipelineStates(states)
    {}
    vk::raii::Pipeline& GetGraphicsPipeline() { return GraphicsPipeline; }
    const States& GetStates() const { return PipelineStates; }
private:
    vk::raii::Pipeline GraphicsPipeline;
    States PipelineStates;
};

#endif