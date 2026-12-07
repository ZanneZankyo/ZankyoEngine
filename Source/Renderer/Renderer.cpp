#include "Renderer.h"
#include "RHI/RHI.h"
#include "RHI/RHICommandBuffer.h"
#include "RHI/RHISync.h"

namespace
{
    Renderer* sInstance = nullptr;
}

Renderer::Renderer()
{
    if (sInstance == nullptr)
    {
        sInstance = this;
    }
    RHI* instance = RHI::GetInstance();
    PresentCompleteSemaphore = instance->CreateSemaphore();
    RenderFinishedSemaphore = instance->CreateSemaphore();
    DrawFence = instance->CreateFence();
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
    
    DrawFence->Wait();
    DrawFence->Reset();
    
    RHICommandBuffer& commandBuffer = *(rhi->GetCommandBuffer());
    commandBuffer.Begin();
    RHITexture* SwapChain = rhi->GetSwapChainTexture(SwapChainIndex);
    commandBuffer.TransitionImageLayout(SwapChain, 
    RHIImageLayout::Undefined, RHIImageLayout::ColorAttachment, 
    RHIAccessMask::None, RHIAccessMask::ColorAttachmentWrite,
    RHIPipelineStateMask::ColorAttachmentOutput, RHIPipelineStateMask::ColorAttachmentOutput);
    commandBuffer.BeginRendering(SwapChain, SwapChainIndex);
    
    RHIGraphicsPipelineDesc graphicsPipelineDesc;
    std::string spvFilePath = "Shaders/Engine/Triangle.spv";
    graphicsPipelineDesc.VertexShader = rhi->CreateShaderModule(spvFilePath, RHIShaderType::Vertex);
    graphicsPipelineDesc.PixelShader = rhi->CreateShaderModule(spvFilePath, RHIShaderType::Pixel);
    graphicsPipelineDesc.Name = spvFilePath;
    RHIGraphicsPipeline* graphicsPipeline = rhi->CreateGraphicsPipeline(graphicsPipelineDesc);
    commandBuffer.BindGraphicsPipeline(graphicsPipeline);
    
    commandBuffer.Draw(3,1);
    
    commandBuffer.EndRendering();
    commandBuffer.TransitionImageLayout(SwapChain, 
        RHIImageLayout::ColorAttachment, RHIImageLayout::PresentSrc,
        RHIAccessMask::ColorAttachmentWrite, RHIAccessMask::None,
        RHIPipelineStateMask::ColorAttachmentOutput, RHIPipelineStateMask::BottomOfPipe);
    commandBuffer.End();
    
    rhi->Submit(&commandBuffer, PresentCompleteSemaphore.Get(), RenderFinishedSemaphore.Get(), DrawFence.Get(), SwapChainIndex);
}

Renderer* Renderer::GetInstance()
{
    return sInstance;
}
