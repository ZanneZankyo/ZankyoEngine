#pragma once

#ifdef RHI_VULKAN

#include "../RHITypes.h"
#include "VulkanIncludes.h"
#include "Math/Color.h"

inline vk::PrimitiveTopology ToVulkanType(const RHIPrimitiveTopology primitiveTopology)
{
    switch (primitiveTopology)
    {
    case RHIPrimitiveTopology::PointList:
        return vk::PrimitiveTopology::ePointList;
    case RHIPrimitiveTopology::LineList:
        return vk::PrimitiveTopology::eLineList;
    case RHIPrimitiveTopology::LineStrip:
        return vk::PrimitiveTopology::eLineStrip;
    case RHIPrimitiveTopology::TriangleList:
        return vk::PrimitiveTopology::eTriangleList;
    case RHIPrimitiveTopology::TriangleStrip:
        return vk::PrimitiveTopology::eTriangleStrip;
    }
    return vk::PrimitiveTopology::eTriangleList;
}

inline vk::PolygonMode ToVulkanType(const RHIPolygonMode polygonMode)
{
    switch (polygonMode)
    {
    case RHIPolygonMode::Point:
        return vk::PolygonMode::ePoint;
    case RHIPolygonMode::Line:
        return vk::PolygonMode::eLine;
    case RHIPolygonMode::Fill:
        return vk::PolygonMode::eFill;
    }
    return vk::PolygonMode::eFill;
}

inline vk::CullModeFlags ToVulkanType(const RHICullMode cullMode)
{
    switch (cullMode) 
    {
    case RHICullMode::None:
        return vk::CullModeFlagBits::eNone;
    case RHICullMode::Front:
        return vk::CullModeFlagBits::eFront;
    case RHICullMode::Back:
        return vk::CullModeFlagBits::eBack;
    case RHICullMode::FrontAndBack:
        return vk::CullModeFlagBits::eFrontAndBack;
    }
    return vk::CullModeFlagBits::eBack;
}

inline vk::FrontFace ToVulkanType(const RHIFrontFace frontFace)
{
    switch (frontFace) 
    {
    case RHIFrontFace::Clockwise:
        return vk::FrontFace::eClockwise;
    case RHIFrontFace::CounterClockwise:
        return vk::FrontFace::eCounterClockwise;
    }
    return vk::FrontFace::eCounterClockwise;
}

inline vk::BlendFactor ToVulkanType(const RHIBlendFactor blendFactor)
{
    switch (blendFactor) 
    {
    case RHIBlendFactor::SrcColor:
        return vk::BlendFactor::eSrcColor;
    case RHIBlendFactor::OneMinusSrcColor:
        return vk::BlendFactor::eOneMinusSrcColor;
    case RHIBlendFactor::SrcAlpha:
        return vk::BlendFactor::eSrcAlpha;
    case RHIBlendFactor::OneMinusSrcAlpha:
        return vk::BlendFactor::eOneMinusSrcAlpha;
    case RHIBlendFactor::DstColor:
        return vk::BlendFactor::eDstColor;
    case RHIBlendFactor::OneMinusDstColor:
        return vk::BlendFactor::eOneMinusDstColor;
    case RHIBlendFactor::DstAlpha:
        return vk::BlendFactor::eDstAlpha;
    case RHIBlendFactor::OneMinusDestAlpha:
        return vk::BlendFactor::eOneMinusDstAlpha;
    case RHIBlendFactor::One:
        return vk::BlendFactor::eOne;
    case RHIBlendFactor::Zero:
        return vk::BlendFactor::eZero;
    }
    return vk::BlendFactor::eSrcAlpha;
}

inline vk::BlendOp ToVulkanType(const RHIBlendOperation blendOperation)
{
    switch (blendOperation) 
    {
    case RHIBlendOperation::Add:
        return vk::BlendOp::eAdd;
    case RHIBlendOperation::Multiply:
        return vk::BlendOp::eMultiplyEXT;
    case RHIBlendOperation::Minus:
        return vk::BlendOp::eMinusEXT;
    case RHIBlendOperation::Min:
        return vk::BlendOp::eMin;
    case RHIBlendOperation::Max:
        return vk::BlendOp::eMax;
    }
    return vk::BlendOp::eAdd;
}

inline vk::ColorComponentFlags ToVulkanType(const RHIColorMask colorMask)
{
    vk::ColorComponentFlags flags = {};
    if (HasAnyFlags(colorMask, RHIColorMask::Red))
    {
        flags |= vk::ColorComponentFlagBits::eR;
    }
    if (HasAnyFlags(colorMask, RHIColorMask::Green))
    {
        flags |= vk::ColorComponentFlagBits::eG;
    }
    if (HasAnyFlags(colorMask, RHIColorMask::Blue))
    {
        flags |= vk::ColorComponentFlagBits::eB;
    }
    if (HasAnyFlags(colorMask, RHIColorMask::Alpha))
    {
        flags |= vk::ColorComponentFlagBits::eA;
    }
    return flags;
}

inline vk::Bool32 ToVulkanType(const bool boolean)
{
    return boolean ? vk::True : vk::False;
}

inline vk::ClearColorValue ToVulkanClearColorValue(const Color4f& color)
{
    return vk::ClearColorValue(color.R, color.G, color.B, color.A);
}

inline vk::ImageLayout ToVulkanType(const RHIImageLayout layout)
{
    switch (layout) {
    case RHIImageLayout::Undefined:
        return vk::ImageLayout::eUndefined;
    case RHIImageLayout::ColorAttachment:
        return vk::ImageLayout::eColorAttachmentOptimal;
    case RHIImageLayout::DepthStencilAttachment:
        return vk::ImageLayout::eDepthAttachmentOptimal;
    case RHIImageLayout::PresentSrc:
        return vk::ImageLayout::ePresentSrcKHR;
    }
    return vk::ImageLayout::eUndefined;
}

inline vk::AccessFlags2 ToVulkanType(const RHIAccessMask accessMask)
{
    vk::AccessFlags2 flags = {};
    if (HasAnyFlags(accessMask, RHIAccessMask::ColorAttachmentWrite))
    {
        flags |= vk::AccessFlagBits2::eColorAttachmentWrite;
    }
    if (HasAnyFlags(accessMask, RHIAccessMask::ColorAttachmentRead))
    {
        flags |= vk::AccessFlagBits2::eColorAttachmentRead;
    }
    if (HasAnyFlags(accessMask, RHIAccessMask::DepthStencilAttachmentWrite))
    {
        flags |= vk::AccessFlagBits2::eDepthStencilAttachmentWrite;
    }
    if (HasAnyFlags(accessMask, RHIAccessMask::DepthStencilAttachmentRead))
    {
        flags |= vk::AccessFlagBits2::eDepthStencilAttachmentRead;
    }
    return flags;
}

inline vk::PipelineStageFlags2 ToVulkanType(const RHIPipelineStateMask stageMask)
{
    vk::PipelineStageFlags2 flags;
    if (HasAnyFlags(stageMask, RHIPipelineStateMask::ColorAttachmentOutput))
    {
        flags |= vk::PipelineStageFlagBits2::eColorAttachmentOutput;
    }
    if (HasAnyFlags(stageMask, RHIPipelineStateMask::BottomOfPipe))
    {
        flags |= vk::PipelineStageFlagBits2::eBottomOfPipe;
    }
    return flags;
}

#endif
