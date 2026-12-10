#include "VulkanCommandBuffer.h"

#include "Vulkan.h"
#include "VulkanTypes.h"
#include "VulkanGraphicsPipeline.h"
#include "VulkanTexture.h"
#include "VulkanBuffer.h"

#ifdef RHI_VULKAN

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <type_traits>

#include "FrameConstantsLayout.generated.h"

namespace
{
    constexpr uint32 FrameConstantsBufferBytes = 4 * 1024;

    using ShaderTypes::FrameConstants;
    static_assert(std::is_standard_layout_v<FrameConstants>);
    static_assert(std::is_trivially_copyable_v<FrameConstants>);
}

VulkanCommandBuffer::VulkanCommandBuffer(vk::raii::CommandBuffer&& commandBuffer, uint32 frameConstantsStride) noexcept
    : FrameConstantsStride(frameConstantsStride),
      FrameConstantsPerBuffer(std::max(1u, FrameConstantsBufferBytes / frameConstantsStride)),
      CommandBuffer(std::move(commandBuffer))
{}

void VulkanCommandBuffer::Begin()
{
    CommandBuffer.begin({});
    FrameConstantsCount = 0;
    BoundGraphicsPipeline = nullptr;
    Vulkan* rhi = Vulkan::GetInstance();
    CommandBuffer.bindDescriptorSets(vk::PipelineBindPoint::eGraphics, rhi->GetBindlessPipelineLayout(),
        0, rhi->GetBindlessSet(), {});
}

void VulkanCommandBuffer::End()
{
    CommandBuffer.end();
}

void VulkanCommandBuffer::TransitionImageLayout(
    RHITexture* texture, RHIImageLayout oldLayout, RHIImageLayout newLayout,
    RHIAccessMask srcAccess, RHIAccessMask dstAccess, RHIPipelineStateMask srcStageMask,
    RHIPipelineStateMask dstStageMask
    )
{
    vk::ImageMemoryBarrier2 barrier = {
        .srcStageMask        = ToVulkanType(srcStageMask),
        .srcAccessMask       = ToVulkanType(srcAccess),
        .dstStageMask        = ToVulkanType(dstStageMask),
        .dstAccessMask       = ToVulkanType(dstAccess),
        .oldLayout           = ToVulkanType(oldLayout),
        .newLayout           = ToVulkanType(newLayout),
        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
        .image               = static_cast<VulkanTexture*>(texture)->GetImage(),
        .subresourceRange    = {
            .aspectMask     = GetVulkanImageAspects(texture->GetDesc().Format),
            .baseMipLevel   = 0,
            .levelCount     = 1,
            .baseArrayLayer = 0,
            .layerCount     = 1}
    };
    
    vk::DependencyInfo dependencyInfo = {
        .dependencyFlags         = {},
        .imageMemoryBarrierCount = 1,
        .pImageMemoryBarriers    = &barrier};
    CommandBuffer.pipelineBarrier2(dependencyInfo);
}

void VulkanCommandBuffer::BeginRendering(RHITexture* renderTarget, uint32 swapChainIndex,
    RHIDepthStencilClearValue depthStencilClear)
{
    auto* depthStencilTarget = static_cast<VulkanTexture*>(Vulkan::GetInstance()->GetSwapChainDepthStencilTexture(swapChainIndex));
    const auto depthStencilStages = RHIPipelineStateMask::EarlyFragmentTests | RHIPipelineStateMask::LateFragmentTests;
    TransitionImageLayout(depthStencilTarget, RHIImageLayout::Undefined, RHIImageLayout::DepthStencilAttachment,
        RHIAccessMask::DepthStencilAttachmentWrite,
        RHIAccessMask::DepthStencilAttachmentRead | RHIAccessMask::DepthStencilAttachmentWrite,
        depthStencilStages, depthStencilStages);

    vk::ClearValue clearValue = {{0.0f, 0.0f, 0.0f, 1.0f}};
    vk::RenderingAttachmentInfo attachmentInfo = {
        .imageView   = static_cast<VulkanTexture*>(renderTarget)->GetImageView(),
        .imageLayout = vk::ImageLayout::eColorAttachmentOptimal,
        .loadOp      = vk::AttachmentLoadOp::eClear,
        .storeOp     = vk::AttachmentStoreOp::eStore,
        .clearValue  = clearValue};
    const vk::RenderingAttachmentInfo depthStencilAttachment{
        .imageView = depthStencilTarget->GetImageView(),
        .imageLayout = vk::ImageLayout::eDepthStencilAttachmentOptimal,
        .loadOp = vk::AttachmentLoadOp::eClear,
        .storeOp = vk::AttachmentStoreOp::eDontCare,
        .clearValue = vk::ClearValue{vk::ClearDepthStencilValue{depthStencilClear.Depth, depthStencilClear.Stencil}}
    };
    vk::Extent2D extent = {renderTarget->GetDesc().Dimension.x, renderTarget->GetDesc().Dimension.y};
    vk::RenderingInfo renderingInfo = {
        .renderArea           = {
            .offset = {0, 0}, 
            .extent = extent
        },
        .layerCount           = 1,
        .colorAttachmentCount = 1,
        .pColorAttachments    = &attachmentInfo,
        .pDepthAttachment     = &depthStencilAttachment,
        .pStencilAttachment   = &depthStencilAttachment};
    
    CommandBuffer.beginRendering(renderingInfo);
}

void VulkanCommandBuffer::EndRendering()
{
    CommandBuffer.endRendering();
}

void VulkanCommandBuffer::BindGraphicsPipeline(RHIGraphicsPipeline* graphicsPipeline)
{
    auto* pipeline = static_cast<VulkanGraphicsPipeline*>(graphicsPipeline);
    CommandBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics, *pipeline->GetGraphicsPipeline());
    BoundGraphicsPipeline = pipeline;
    const auto& states = pipeline->GetStates();
    if (states.UseDynamicBlendStates)
    {
        SetBlendStates(states.Blend);
    }
    if (states.UseDynamicDepthStencilStates)
    {
        SetDepthStates(states.Depth);
        SetStencilState(states.Stencil);
    }
}

void VulkanCommandBuffer::SetBlendStates(const RHIBlendStates& states)
{
    if (!BoundGraphicsPipeline || !BoundGraphicsPipeline->GetStates().UseDynamicBlendStates)
    {
        throw std::logic_error("SetBlendStates requires a bound graphics pipeline with dynamic blend state");
    }

    const auto advancedOperation = Vulkan::GetInstance()->GetAdvancedBlendOperation(states, true);
    const auto blend = ToVulkanType(states);
    CommandBuffer.setColorBlendEnableEXT(0, blend.blendEnable);
    CommandBuffer.setColorWriteMaskEXT(0, blend.colorWriteMask);
    if (advancedOperation)
    {
        const vk::ColorBlendAdvancedEXT equation{
            .advancedBlendOp = *advancedOperation,
            .srcPremultiplied = vk::True,
            .dstPremultiplied = vk::True,
            .blendOverlap = vk::BlendOverlapEXT::eUncorrelated
        };
        CommandBuffer.setColorBlendAdvancedEXT(0, equation);
        return;
    }

    const vk::ColorBlendEquationEXT equation{
        .srcColorBlendFactor = blend.srcColorBlendFactor,
        .dstColorBlendFactor = blend.dstColorBlendFactor,
        .colorBlendOp = blend.colorBlendOp,
        .srcAlphaBlendFactor = blend.srcAlphaBlendFactor,
        .dstAlphaBlendFactor = blend.dstAlphaBlendFactor,
        .alphaBlendOp = blend.alphaBlendOp
    };
    CommandBuffer.setColorBlendEquationEXT(0, equation);
}

void VulkanCommandBuffer::SetDepthStates(const RHIDepthStates& states)
{
    if (!BoundGraphicsPipeline || !BoundGraphicsPipeline->GetStates().UseDynamicDepthStencilStates)
    {
        throw std::logic_error("SetDepthStates requires a bound graphics pipeline with dynamic depth/stencil state");
    }

    const auto compareOp = ToVulkanType(states.DepthCompareOperation);
    CommandBuffer.setDepthTestEnable(ToVulkanType(states.DepthTestEnabled));
    CommandBuffer.setDepthWriteEnable(ToVulkanType(states.DepthWriteEnabled));
    CommandBuffer.setDepthCompareOp(compareOp);
}

void VulkanCommandBuffer::SetStencilState(const RHIStencilState& state)
{
    if (!BoundGraphicsPipeline || !BoundGraphicsPipeline->GetStates().UseDynamicDepthStencilStates)
    {
        throw std::logic_error("SetStencilState requires a bound graphics pipeline with dynamic depth/stencil state");
    }

    const auto front = ToVulkanType(state.Front);
    const auto back = ToVulkanType(state.Back);
    CommandBuffer.setStencilTestEnable(ToVulkanType(state.StencilTestEnabled));
    const auto setStencilFace = [this](vk::StencilFaceFlagBits face, const vk::StencilOpState& state)
    {
        CommandBuffer.setStencilOp(face, state.failOp, state.passOp, state.depthFailOp, state.compareOp);
        CommandBuffer.setStencilCompareMask(face, state.compareMask);
        CommandBuffer.setStencilWriteMask(face, state.writeMask);
        CommandBuffer.setStencilReference(face, state.reference);
    };
    setStencilFace(vk::StencilFaceFlagBits::eFront, front);
    setStencilFace(vk::StencilFaceFlagBits::eBack, back);
}

void VulkanCommandBuffer::SetFrameConstants(const ShaderTypes::FrameConstants& constants)
{
    const size_t bufferIndex = FrameConstantsCount / FrameConstantsPerBuffer;
    const uint32 offset = static_cast<uint32>(FrameConstantsCount % FrameConstantsPerBuffer) * FrameConstantsStride;
    if (bufferIndex == FrameConstantsBuffers.size())
    {
        AllocateFrameConstantsBuffer();
    }

    // Each bind reserves its own data for the lifetime of this recording.
    const auto& frameBuffer = FrameConstantsBuffers[bufferIndex];
    auto* data = static_cast<std::byte*>(frameBuffer.Buffer->MapData());
    std::memcpy(data + offset, &constants, sizeof(constants));
    frameBuffer.Buffer->UnmapData();
    CommandBuffer.bindDescriptorSets(vk::PipelineBindPoint::eGraphics, Vulkan::GetInstance()->GetBindlessPipelineLayout(),
        1, *frameBuffer.Set, offset);
    ++FrameConstantsCount;
}

void VulkanCommandBuffer::AllocateFrameConstantsBuffer()
{
    Vulkan* rhi = Vulkan::GetInstance();
    auto& device = rhi->GetLogicalDevice();
    FrameConstantsBuffer frameBuffer;
    frameBuffer.Buffer.Reset(rhi->CreateBuffer({
        .ByteSize = FrameConstantsStride * FrameConstantsPerBuffer,
        .Usage = RHIBufferUsageMask::UniformBuffer
    }));

    const vk::DescriptorPoolSize poolSize{.type = vk::DescriptorType::eUniformBufferDynamic, .descriptorCount = 1};
    frameBuffer.Pool = vk::raii::DescriptorPool(device, {
        .flags = vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet,
        .maxSets = 1,
        .poolSizeCount = 1,
        .pPoolSizes = &poolSize
    });
    const auto layout = rhi->GetFrameConstantsSetLayout();
    auto sets = device.allocateDescriptorSets({
        .descriptorPool = *frameBuffer.Pool,
        .descriptorSetCount = 1,
        .pSetLayouts = &layout
    });
    frameBuffer.Set = std::move(sets.front());

    auto* buffer = static_cast<VulkanBuffer*>(frameBuffer.Buffer.Get());
    const vk::DescriptorBufferInfo bufferInfo{.buffer = *buffer->GetBuffer(), .offset = 0, .range = sizeof(FrameConstants)};
    const vk::WriteDescriptorSet write{
        .dstSet = *frameBuffer.Set,
        .dstBinding = 0,
        .descriptorCount = 1,
        .descriptorType = vk::DescriptorType::eUniformBufferDynamic,
        .pBufferInfo = &bufferInfo
    };
    device.updateDescriptorSets(write, {});
    FrameConstantsBuffers.push_back(std::move(frameBuffer));
}

void VulkanCommandBuffer::SetDrawResources(const ShaderTypes::RHIDrawResources& resources)
{
    CommandBuffer.pushConstants(Vulkan::GetInstance()->GetBindlessPipelineLayout(),
        vk::ShaderStageFlagBits::eAllGraphics, 0, sizeof(resources), &resources);
}

void VulkanCommandBuffer::SetViewPort(const AABB2f& rect, float nearPlane, float farPlane)
{
    CommandBuffer.setViewport(0, vk::Viewport(rect.Min.x, rect.Min.y, rect.Max.x, rect.Max.y, nearPlane, farPlane));
}

void VulkanCommandBuffer::SetScissor(const AABB2i& rect)
{
    CommandBuffer.setScissor(0, vk::Rect2D(vk::Offset2D(rect.Min.x, rect.Min.y), vk::Extent2D(rect.Max.x - rect.Min.x, rect.Max.y - rect.Min.y)));
}

void VulkanCommandBuffer::Draw(int vertexCount, int instanceCount, int firstVertexId, int firstInstanceId)
{
    CommandBuffer.draw(vertexCount, instanceCount, firstVertexId, firstInstanceId);
}

void VulkanCommandBuffer::DrawIndexed(int indexCount, int instanceCount, int firstVertexId, int VertexOffset, int firstInstanceId)
{
    CommandBuffer.drawIndexed(indexCount, instanceCount, firstVertexId, VertexOffset, firstInstanceId);
}

void VulkanCommandBuffer::BindIndexBuffer(RHIBuffer* indexBuffer)
{
    VulkanBuffer* vulkanIndexBuffer = static_cast<VulkanBuffer*>(indexBuffer);
    CommandBuffer.bindIndexBuffer(vulkanIndexBuffer->GetBuffer(), 0, vk::IndexType::eUint32);
}

#endif
