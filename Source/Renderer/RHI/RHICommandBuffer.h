#pragma once
#include "RHITypes.h"
#include "Math/Color.h"

class RHITexture;
class RHIGraphicsPipeline;
class RHIBuffer;

class RHICommandBuffer
{
public:
    virtual ~RHICommandBuffer() = default;
    virtual void Begin() = 0;
    virtual void End() = 0;
    virtual void TransitionImageLayout(
        RHITexture* texture, RHIImageLayout oldLayout, RHIImageLayout newLayout,
        RHIAccessMask srcAccess, RHIAccessMask dstAccess,
        RHIPipelineStateMask srcStageMask, RHIPipelineStateMask dstStageMask
        ) = 0;
    //virtual void SetRenderTarget(RHITexture* texture);
    virtual void BeginRendering(RHITexture* renderTarget, uint32 swapChainIndex, const Color4f& clearColor = {0.f, 0.f, 0.f, 1.f}, 
        RHIDepthStencilClearValue depthStencilClear = {}) = 0;
    virtual void EndRendering() = 0;
    virtual void BindGraphicsPipeline(RHIGraphicsPipeline* graphicsPipeline) = 0;
    // Override the bound pipeline's defaults when the corresponding dynamic state is enabled.
    virtual void SetBlendStates(const RHIBlendStates& states) = 0;
    virtual void SetDepthStates(const RHIDepthStates& states) = 0;
    virtual void SetStencilState(const RHIStencilState& state) = 0;
    virtual void BindIndexBuffer(RHIBuffer* indexBuffer) = 0;
    // Applies to subsequent graphics draws in this recording.
    virtual void SetFrameConstants(const ShaderTypes::FrameConstants& constants) = 0;
    virtual void SetDrawResources(const ShaderTypes::RHIDrawResources& resources) = 0;
    virtual void SetViewPort(const AABB2f& rect, float nearPlane, float farPlane) = 0;
    virtual void SetScissor(const AABB2i& rect) = 0;
    virtual void Draw(int vertexCount, int instanceCount, int firstVertexId = 0, int firstInstanceId = 0) = 0;
    virtual void DrawIndexed(int indexCount, int instanceCount, int firstVertexId = 0, int VertexOffset = 0, int firstInstanceId = 0) = 0;
};
