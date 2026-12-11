#include "Renderer.h"
#include "RHI/RHI.h"
#include "RHI/RHICommandBuffer.h"
#include "RHI/RHISync.h"
#include "RHI/RHITexture.h"
#include "ShaderDefines.h"

#include <stdexcept>

#include "InstancedPrimitive.h"
#include "Engine/Time.h"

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
    
    SetFullScreenView();
    SetFrameConstants(*this, commandBuffer);
}

void Renderer::RecordRegisteredRenderCommands()
{
    RHICommandBuffer& commandBuffer = GetCommandBuffer();
    IsRecordingCommandBuffer = true;
    for (RenderCommand& viewRenderCommand : ViewRenderCommands)
        {
            if (viewRenderCommand)
            {
                viewRenderCommand(*this, commandBuffer);
            }
        }
    for (RenderCommand& primitiveRenderCommand : PrimitiveRenderCommands)
    {
        if (primitiveRenderCommand)
        {
            primitiveRenderCommand(*this, commandBuffer);
        }
    }
    for (RenderCommand& renderCommand : RenderCommands)
    {
        if (renderCommand)
        {
            renderCommand(*this, commandBuffer);
        }
    }
    IsRecordingCommandBuffer = false;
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
        ShaderDefines::DepthNear, ShaderDefines::DepthFar);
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
    
    ViewRenderCommands.clear();
    PrimitiveRenderCommands.clear();
    RenderCommands.clear();
    
    drawFence->Reset();
    rhi->Submit(&commandBuffer, presentCompleteSemaphore, drawFence, SwapChainIndex);
    
    FrameIndex = (FrameIndex + 1) % MAX_FRAMES_IN_FLIGHT;
}

void Renderer::RegisterRenderCommand(RenderCommand&& renderCommand)
{
    if (!IsRecordingCommandBuffer)
    {
        RenderCommands.emplace_back(std::move(renderCommand));
    }
    else
    {
        throw std::runtime_error("Renderer::RegisterRenderCommand(): called in RecordRegisteredRenderCommands()");
    }
}

void Renderer::DrawPrimitiveInstanced(InstancedPrimitive& primitive)
{
    if (primitive.GetInstanceCount() > 0)
    {
        RHIBuffer* VertexBuffer = primitive.GetVertexBuffer();
        if (primitive.GraphicsPipeline && VertexBuffer)
        {
            auto renderCommand = [&primitive](Renderer& renderer, RHICommandBuffer& commandBuffer)
            {
                commandBuffer.BindGraphicsPipeline(primitive.GraphicsPipeline);
                
                RHIBuffer* VertexBuffer = primitive.GetVertexBuffer();
                RHIBuffer* IndexBuffer = primitive.GetIndexBuffer();
                RHIBuffer* ColorBuffer = primitive.GetColorBuffer();
                RHIBuffer* InstanceBuffer = primitive.GetInstanceBuffer();
                RHIBuffer* InstanceCustomDataBuffer = primitive.GetInstanceCustomDataBuffer();
                
                ShaderTypes::RHIDrawResources resources = {.VertexBufferIndex = VertexBuffer->GetBindlessIndex()};
                if (IndexBuffer)
                {
                    resources.IndexBufferIndex = IndexBuffer->GetBindlessIndex();
                }
                if (ColorBuffer)
                {
                    resources.ColorBufferIndex = ColorBuffer->GetBindlessIndex();
                }
                if (InstanceBuffer)
                {
                    resources.InstanceBufferIndex = InstanceBuffer->GetBindlessIndex();
                }
                if (InstanceCustomDataBuffer)
                {
                    resources.InstanceCustomDataBufferIndex = InstanceCustomDataBuffer->GetBindlessIndex();
                }
                    
                commandBuffer.SetDrawResources(resources);
                if (IndexBuffer)
                {
                    commandBuffer.BindIndexBuffer(IndexBuffer);
                    commandBuffer.DrawIndexed(primitive.GetIndexCount(), primitive.GetInstanceCount());
                }
                else
                {
                    commandBuffer.Draw(primitive.GetVertexCount(), primitive.GetInstanceCount());
                }
            };
            
            if (IsRecordingCommandBuffer)
            {
                renderCommand(*this, GetCommandBuffer());
            }
            else
            {
                PrimitiveRenderCommands.emplace_back(renderCommand);
            }
        }
        else
        {
            if (!primitive.GraphicsPipeline)
            {
                throw std::runtime_error("Renderer::DrawPrimitive() - invalid graphics pipeline!");
            }
            else if (!VertexBuffer)
            {
                throw std::runtime_error("Renderer::DrawPrimitive() - invalid vertex buffer!");
            }
            
        }
    }
}

void Renderer::SetView(const View& view)
{
    if (IsRecordingCommandBuffer)
    {
        RenderView = view;
        SetFrameConstants(*this, GetCommandBuffer());
    }
    else
    {
        ViewRenderCommands.emplace_back(
            [this, view](Renderer& renderer, RHICommandBuffer& commandBuffer)
            {
                RenderView = view;
                SetFrameConstants(renderer, commandBuffer);
            });
    }
}

Renderer* Renderer::GetInstance()
{
    return sInstance;
}

void Renderer::SetFrameConstants(Renderer& renderer, RHICommandBuffer& commandBuffer)
{
    ShaderTypes::FrameConstants frameConstants = {
        .ViewProjMatrix = RenderView.GetViewProjMatrix(), 
        .CameraPosition = RenderView.ViewPosition, 
        .Time = Time::GetTime()
    };
    commandBuffer.SetFrameConstants(frameConstants);
}

RHICommandBuffer& Renderer::GetCommandBuffer() const
{
    RHI* rhi = RHI::GetInstance();
    return *rhi->GetCommandBuffer(FrameIndex);
}
