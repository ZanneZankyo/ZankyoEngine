#pragma once

#ifdef RHI_VULKAN

#include "VulkanIncludes.h"
#include "../RHICommandBuffer.h"

class RHIBuffer;

class VulkanCommandBuffer final : public RHICommandBuffer
{
public:
    explicit VulkanCommandBuffer(vk::raii::CommandBuffer&& commandBuffer) noexcept
        : CommandBuffer(std::move(commandBuffer))
    {}
    
    void Begin() override;
    void End() override;
    void TransitionImageLayout(
        RHITexture* texture, RHIImageLayout oldLayout, RHIImageLayout newLayout,
        RHIAccessMask srcAccess, RHIAccessMask dstAccess,
        RHIPipelineStateMask srcStageMask, RHIPipelineStateMask dstStageMask
        ) override;
    void BeginRendering(RHITexture* texture, uint32 swapChainIndex) override;
    void EndRendering() override;
    void BindGraphicsPipeline(RHIGraphicsPipeline* graphicsPipeline) override;
    void SetDrawResources(const ShaderTypes::RHIDrawResources& resources) override;
    void SetViewPort(const AABB2f& rect, float nearPlane, float farPlane) override;
    void SetScissor(const AABB2i& rect) override;
    void Draw(int vertexCount, int instanceCount, int firstVertexId, int firstInstanceId) override;
    void DrawIndexed(int indexCount, int instanceCount, int firstVertexId, int VertexOffset, int firstInstanceId) override;
    void BindIndexBuffer(RHIBuffer* indexBuffer) override;
    vk::raii::CommandBuffer& GetCommandBuffer() { return CommandBuffer; }

private:
    vk::raii::CommandBuffer CommandBuffer;
};

#endif