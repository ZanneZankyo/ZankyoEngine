#include "VulkanCommandBuffer.h"

#include "Vulkan.h"
#include "VulkanTypes.h"
#include "VulkanGraphicsPipeline.h"
#include "VulkanTexture.h"
#include "VulkanBuffer.h"

#ifdef RHI_VULKAN

void VulkanCommandBuffer::Begin()
{
    CommandBuffer.begin({});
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
            .aspectMask     = vk::ImageAspectFlagBits::eColor,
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

void VulkanCommandBuffer::BeginRendering(RHITexture* renderTarget, uint32 swapChainIndex)
{
    Vulkan* instance = static_cast<Vulkan*>(RHI::GetInstance());
    vk::ClearValue clearValue = {{0.0f, 0.0f, 0.0f, 1.0f}};
    vk::RenderingAttachmentInfo attachmentInfo = {
        .imageView   = instance->GetSwapChainView(swapChainIndex),
        .imageLayout = vk::ImageLayout::eColorAttachmentOptimal,
        .loadOp      = vk::AttachmentLoadOp::eClear,
        .storeOp     = vk::AttachmentStoreOp::eStore,
        .clearValue  = clearValue};
    vk::Extent2D extent = {renderTarget->GetDesc().Dimension.x, renderTarget->GetDesc().Dimension.y};
    vk::RenderingInfo renderingInfo = {
        .renderArea           = {
            .offset = {0, 0}, 
            .extent = extent
        },
        .layerCount           = 1,
        .colorAttachmentCount = 1,
        .pColorAttachments    = &attachmentInfo};
    
    CommandBuffer.beginRendering(renderingInfo);
}

void VulkanCommandBuffer::EndRendering()
{
    CommandBuffer.endRendering();
}

void VulkanCommandBuffer::BindGraphicsPipeline(RHIGraphicsPipeline* graphicsPipeline)
{
    VulkanGraphicsPipeline* vulkanGraphicsPipeline = static_cast<VulkanGraphicsPipeline*>(graphicsPipeline);
    CommandBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics, *vulkanGraphicsPipeline->GetGraphicsPipeline());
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
