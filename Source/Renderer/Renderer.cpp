#include "Renderer.h"
#include "RHI/RHI.h"
#include "RHI/RHICommandBuffer.h"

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
    
}

void Renderer::Render()
{
    RHI* rhi = RHI::GetInstance();
    RHICommandBuffer& commandBuffer = *(rhi->GetCommandBuffer());
    commandBuffer.Begin();
    RHITexture* SwapChain = rhi->GetSwapChainTexture(SwapChainIndex);
    commandBuffer.TransitionImageLayout(SwapChain, 
    RHIImageLayout::Undefined, RHIImageLayout::ColorAttachment, 
    RHIAccessMask::None, RHIAccessMask::ColorAttachmentWrite,
    RHIPipelineStateMask::ColorAttachmentOutput, RHIPipelineStateMask::ColorAttachmentOutput);
    commandBuffer.BeginRendering(SwapChain);
    
    RHIGraphicsPipelineDesc graphicsPipelineDesc;
    graphicsPipelineDesc.VertexShader = RHI::CreateShaderModule("./Shaders/Triangle.spv");
    RHI::CreateGraphicsPipeline(graphicsPipelineDesc);
    commandBuffer.BindGraphicsPipeline();
    
    commandBuffer.Draw(3,1);
    
    commandBuffer.EndRendering();
    commandBuffer.TransitionImageLayout(SwapChain, 
        RHIImageLayout::ColorAttachment, RHIImageLayout::PresentSrc,
        RHIAccessMask::ColorAttachmentWrite, RHIAccessMask::None,
        RHIPipelineStateMask::ColorAttachmentOutput, RHIPipelineStateMask::BottomOfPipe);
    commandBuffer.End();
}

Renderer* Renderer::GetInstance()
{
    return sInstance;
}
