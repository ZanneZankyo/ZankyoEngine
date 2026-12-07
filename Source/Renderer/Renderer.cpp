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
    const uint32 swapChainIndex = *imageIndex;
    
    RHICommandBuffer& commandBuffer = *rhi->GetCommandBuffer(FrameIndex);
    commandBuffer.Begin();
    
    RHITexture* renderTarget = rhi->GetSwapChainTexture(swapChainIndex);
    commandBuffer.TransitionImageLayout(renderTarget,
        RHIImageLayout::Undefined, RHIImageLayout::ColorAttachment,
        RHIAccessMask::None, RHIAccessMask::ColorAttachmentWrite,
        RHIPipelineStateMask::ColorAttachmentOutput, RHIPipelineStateMask::ColorAttachmentOutput);
    commandBuffer.BeginRendering(renderTarget, swapChainIndex);
    
    RHIGraphicsPipelineDesc graphicsPipelineDesc;
    std::string spvFilePath = "Shaders/Engine/Triangle.spv";
    graphicsPipelineDesc.VertexShader = rhi->CreateShaderModule(spvFilePath, RHIShaderType::Vertex);
    graphicsPipelineDesc.PixelShader = rhi->CreateShaderModule(spvFilePath, RHIShaderType::Pixel);
    graphicsPipelineDesc.Name = spvFilePath + spvFilePath;
    RHIGraphicsPipeline* graphicsPipeline = rhi->CreateGraphicsPipeline(graphicsPipelineDesc);
    commandBuffer.BindGraphicsPipeline(graphicsPipeline);

    // Dynamic renderings
    const auto& extent = renderTarget->GetDesc().Dimension;
    commandBuffer.SetViewPort({{0.0f, 0.0f}, {static_cast<float>(extent.x), static_cast<float>(extent.y)}}, 0.0f, 1.0f);
    commandBuffer.SetScissor({{0, 0}, {static_cast<int>(extent.x), static_cast<int>(extent.y)}});
    commandBuffer.Draw(3, 1);

    commandBuffer.EndRendering();
    commandBuffer.TransitionImageLayout(renderTarget,
        RHIImageLayout::ColorAttachment, RHIImageLayout::PresentSrc,
        RHIAccessMask::ColorAttachmentWrite, RHIAccessMask::None,
        RHIPipelineStateMask::ColorAttachmentOutput, RHIPipelineStateMask::BottomOfPipe);
    commandBuffer.End();
    
    drawFence->Reset();
    rhi->Submit(&commandBuffer, presentCompleteSemaphore, drawFence, swapChainIndex);
    
    FrameIndex = (FrameIndex + 1) % MAX_FRAMES_IN_FLIGHT;
}

Renderer* Renderer::GetInstance()
{
    return sInstance;
}
