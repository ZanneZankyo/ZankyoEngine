#pragma once

#ifdef RHI_VULKAN

#include "VulkanIncludes.h"
#include "../RHIBuffer.h"
#include "../RHICommandBuffer.h"

class VulkanGraphicsPipeline;

class VulkanCommandBuffer final : public RHICommandBuffer
{
public:
    VulkanCommandBuffer(vk::raii::CommandBuffer&& commandBuffer, uint32 frameConstantsStride) noexcept;
    
    void Begin() override;
    void End() override;
    void TransitionImageLayout(
        RHITexture* texture, RHIImageLayout oldLayout, RHIImageLayout newLayout,
        RHIAccessMask srcAccess, RHIAccessMask dstAccess,
        RHIPipelineStateMask srcStageMask, RHIPipelineStateMask dstStageMask
        ) override;
    void BeginRendering(RHITexture* renderTarget, uint32 swapChainIndex, const Color4f& clearColor,
        RHIDepthStencilClearValue depthStencilClear = {}) override;
    void EndRendering() override;
    void BindGraphicsPipeline(RHIGraphicsPipeline* graphicsPipeline) override;
    void SetBlendStates(const RHIBlendStates& states) override;
    void SetDepthStates(const RHIDepthStates& states) override;
    void SetStencilState(const RHIStencilState& state) override;
    void SetFrameConstants(const ShaderTypes::FrameConstants& constants) override;
    void SetDrawResources(const ShaderTypes::RHIDrawResources& resources) override;
    void SetViewPort(const AABB2f& rect, float nearPlane, float farPlane) override;
    void SetScissor(const AABB2i& rect) override;
    void Draw(int vertexCount, int instanceCount, int firstVertexId, int firstInstanceId) override;
    void DrawIndexed(int indexCount, int instanceCount, int firstVertexId, int VertexOffset, int firstInstanceId) override;
    void BindIndexBuffer(RHIBuffer* indexBuffer) override;
    vk::raii::CommandBuffer& GetCommandBuffer() { return CommandBuffer; }

private:
    struct FrameConstantsBuffer
    {
        UniquePtr<RHIBuffer> Buffer;
        vk::raii::DescriptorPool Pool = nullptr;
        vk::raii::DescriptorSet Set = nullptr;
    };

    void AllocateFrameConstantsBuffer();

    const uint32 FrameConstantsStride;
    const uint32 FrameConstantsPerBuffer;
    size_t FrameConstantsCount = 0;
    std::vector<FrameConstantsBuffer> FrameConstantsBuffers;
    const VulkanGraphicsPipeline* BoundGraphicsPipeline = nullptr;
    vk::raii::CommandBuffer CommandBuffer;
};

#endif