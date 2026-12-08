#include "Renderer.h"
#include "RHI/RHI.h"
#include "RHI/RHICommandBuffer.h"
#include "RHI/RHISync.h"
#include "RHI/RHITexture.h"

#include <stdexcept>

namespace
{
    Renderer* sInstance = nullptr;
}

Renderer::Renderer()
{
    RHI* rhi = RHI::GetInstance();
    
    PresentCompleteSemaphores.reserve(MAX_FRAMES_IN_FLIGHT);
    InFlightFences.reserve(MAX_FRAMES_IN_FLIGHT);
    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i)
    {
        PresentCompleteSemaphores.emplace_back(rhi->CreateSemaphore());
        InFlightFences.emplace_back(rhi->CreateFence());
    }

    if (sInstance == nullptr)
    {
        sInstance = this;
    }
}

Renderer::~Renderer()
{
    if (sInstance == this)
    {
        sInstance = nullptr;
    }
}

void Renderer::Render()
{
    BeginRender();
    RecordRegisteredRenderCommands();
    SubmitAndEndRender();
}

void Renderer::BeginRender()
{
    RHI* rhi = RHI::GetInstance();
    
    RHIFence* drawFence = InFlightFences[FrameIndex].Get();
    if (!drawFence->Wait())
    {
        throw std::runtime_error("Failed to wait for the draw fence");
    }

    RHISemaphore* presentCompleteSemaphore = PresentCompleteSemaphores[FrameIndex].Get();
    const auto imageIndex = rhi->GetNextSwapChainTexture(presentCompleteSemaphore);
    if (!imageIndex)
    {
        return;
    }
    SwapChainIndex = *imageIndex;
    
    RHICommandBuffer& commandBuffer = *rhi->GetCommandBuffer(FrameIndex);
    commandBuffer.Begin();
    
    RHITexture* renderTarget = rhi->GetSwapChainTexture(SwapChainIndex);
    commandBuffer.TransitionImageLayout(renderTarget,
        RHIImageLayout::Undefined, RHIImageLayout::ColorAttachment,
        RHIAccessMask::None, RHIAccessMask::ColorAttachmentWrite,
        RHIPipelineStateMask::ColorAttachmentOutput, RHIPipelineStateMask::ColorAttachmentOutput);
    commandBuffer.BeginRendering(renderTarget, SwapChainIndex);
}

void Renderer::RecordRegisteredRenderCommands()
{
    RHI* rhi = RHI::GetInstance();
    RHICommandBuffer& commandBuffer = *rhi->GetCommandBuffer(FrameIndex);
    for (RenderCommand& renderCommand : RenderCommands)
    {
        if (renderCommand)
        {
            renderCommand(*this, commandBuffer);
        }
    }
}

void Renderer::SetFullScreenView() const
{
    RHI* rhi = RHI::GetInstance();
    RHICommandBuffer& commandBuffer = *rhi->GetCommandBuffer(FrameIndex);
    RHITexture* renderTarget = rhi->GetSwapChainTexture(SwapChainIndex);
    const auto& extent = renderTarget->GetDesc().Dimension;
    const Vector2u frameBufferExtent = rhi->GetFrameBufferSize();
    commandBuffer.SetViewPort(
    {
        {0.0f, 0.0f}, 
        {static_cast<float>(frameBufferExtent.x), static_cast<float>(frameBufferExtent.y)}
    }, 
        0.0f, 1.0f);
    commandBuffer.SetScissor({
        {0, 0}, 
{static_cast<int>(frameBufferExtent.x), static_cast<int>(frameBufferExtent.y)}
    });
}

void Renderer::SubmitAndEndRender()
{
    RHI* rhi = RHI::GetInstance();
    RHICommandBuffer& commandBuffer = *rhi->GetCommandBuffer(FrameIndex);
    RHITexture* renderTarget = rhi->GetSwapChainTexture(SwapChainIndex);
    RHIFence* drawFence = InFlightFences[FrameIndex].Get();
    RHISemaphore* presentCompleteSemaphore = PresentCompleteSemaphores[FrameIndex].Get();
    
    commandBuffer.EndRendering();
    commandBuffer.TransitionImageLayout(renderTarget,
        RHIImageLayout::ColorAttachment, RHIImageLayout::PresentSrc,
        RHIAccessMask::ColorAttachmentWrite, RHIAccessMask::None,
        RHIPipelineStateMask::ColorAttachmentOutput, RHIPipelineStateMask::BottomOfPipe);
    commandBuffer.End();
    
    RenderCommands.clear();
    
    drawFence->Reset();
    rhi->Submit(&commandBuffer, presentCompleteSemaphore, drawFence, SwapChainIndex);
    
    FrameIndex = (FrameIndex + 1) % MAX_FRAMES_IN_FLIGHT;
}

void Renderer::RegisterRenderCommand(RenderCommand&& renderCommand)
{
    RenderCommands.push_back(std::move(renderCommand));
}

Renderer* Renderer::GetInstance()
{
    return sInstance;
}
