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
    PresentCompleteSemaphore = rhi->CreateSemaphore();
    const size_t imageCount = rhi->GetSwapChainTextureCount();
    RenderFinishedSemaphores.reserve(imageCount);
    for (size_t imageIndex = 0; imageIndex < imageCount; ++imageIndex)
    {
        RenderFinishedSemaphores.emplace_back(rhi->CreateSemaphore());
    }
    DrawFence = rhi->CreateFence();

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
    if (!DrawFence->Wait())
    {
        throw std::runtime_error("Failed to wait for the draw fence");
    }

    RHIGraphicsPipelineDesc graphicsPipelineDesc;
    std::string spvFilePath = "Shaders/Engine/Triangle.spv";
    graphicsPipelineDesc.VertexShader = rhi->CreateShaderModule(spvFilePath, RHIShaderType::Vertex);
    graphicsPipelineDesc.PixelShader = rhi->CreateShaderModule(spvFilePath, RHIShaderType::Pixel);
    graphicsPipelineDesc.Name = spvFilePath;
    RHIGraphicsPipeline* graphicsPipeline = rhi->CreateGraphicsPipeline(graphicsPipelineDesc);

    const uint32 swapChainIndex = rhi->GetNextSwapChainTexture(PresentCompleteSemaphore.Get());
    RHITexture* renderTarget = rhi->GetSwapChainTexture(swapChainIndex);
    RHICommandBuffer& commandBuffer = *rhi->GetCommandBuffer();
    commandBuffer.Begin();
    commandBuffer.TransitionImageLayout(renderTarget,
        RHIImageLayout::Undefined, RHIImageLayout::ColorAttachment,
        RHIAccessMask::None, RHIAccessMask::ColorAttachmentWrite,
        RHIPipelineStateMask::ColorAttachmentOutput, RHIPipelineStateMask::ColorAttachmentOutput);
    commandBuffer.BeginRendering(renderTarget, swapChainIndex);
    commandBuffer.BindGraphicsPipeline(graphicsPipeline);

    const auto& extent = renderTarget->GetDesc().Dimension;
    commandBuffer.SetViewPort({{0.0f, 0.0f}, {static_cast<float>(extent.X), static_cast<float>(extent.Y)}}, 0.0f, 1.0f);
    commandBuffer.SetScissor({{0, 0}, {static_cast<int>(extent.X), static_cast<int>(extent.Y)}});
    commandBuffer.Draw(3, 1);

    commandBuffer.EndRendering();
    commandBuffer.TransitionImageLayout(renderTarget,
        RHIImageLayout::ColorAttachment, RHIImageLayout::PresentSrc,
        RHIAccessMask::ColorAttachmentWrite, RHIAccessMask::None,
        RHIPipelineStateMask::ColorAttachmentOutput, RHIPipelineStateMask::BottomOfPipe);
    commandBuffer.End();

    DrawFence->Reset();
    rhi->Submit(&commandBuffer, PresentCompleteSemaphore.Get(), RenderFinishedSemaphores[swapChainIndex].Get(),
        DrawFence.Get(), swapChainIndex);
}

Renderer* Renderer::GetInstance()
{
    return sInstance;
}
