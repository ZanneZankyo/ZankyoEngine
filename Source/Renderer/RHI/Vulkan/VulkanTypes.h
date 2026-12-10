#pragma once

#ifdef RHI_VULKAN

#include <array>
#include <stdexcept>
#include <vector>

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

inline vk::PipelineColorBlendAttachmentState ToVulkanType(const RHIBlendStates& states)
{
    const auto colorWriteMask = ToVulkanType(states.ColorWriteMask);
    if (!states.BlendStateEnabled)
    {
        return {.colorWriteMask = colorWriteMask};
    }

    return {
        .blendEnable = vk::True,
        .srcColorBlendFactor = ToVulkanType(states.SrcColorBlendFactor),
        .dstColorBlendFactor = ToVulkanType(states.DstColorBlendFactor),
        .colorBlendOp = ToVulkanType(states.ColorBlendOperation),
        .srcAlphaBlendFactor = ToVulkanType(states.SrcAlphaBlendFactor),
        .dstAlphaBlendFactor = ToVulkanType(states.DstAlphaBlendFactor),
        .alphaBlendOp = ToVulkanType(states.AlphaBlendOperation),
        .colorWriteMask = colorWriteMask
    };
}

inline vk::CompareOp ToVulkanType(RHICompareOperation operation)
{
    switch (operation)
    {
    case RHICompareOperation::Never: return vk::CompareOp::eNever;
    case RHICompareOperation::Less: return vk::CompareOp::eLess;
    case RHICompareOperation::Equal: return vk::CompareOp::eEqual;
    case RHICompareOperation::LessOrEqual: return vk::CompareOp::eLessOrEqual;
    case RHICompareOperation::Greater: return vk::CompareOp::eGreater;
    case RHICompareOperation::NotEqual: return vk::CompareOp::eNotEqual;
    case RHICompareOperation::GreaterOrEqual: return vk::CompareOp::eGreaterOrEqual;
    case RHICompareOperation::Always: return vk::CompareOp::eAlways;
    }
    throw std::invalid_argument("Unsupported RHI comparison operation");
}

inline vk::StencilOp ToVulkanType(RHIStencilOperation operation)
{
    switch (operation)
    {
    case RHIStencilOperation::Keep: return vk::StencilOp::eKeep;
    case RHIStencilOperation::Zero: return vk::StencilOp::eZero;
    case RHIStencilOperation::Replace: return vk::StencilOp::eReplace;
    case RHIStencilOperation::IncrementAndClamp: return vk::StencilOp::eIncrementAndClamp;
    case RHIStencilOperation::DecrementAndClamp: return vk::StencilOp::eDecrementAndClamp;
    case RHIStencilOperation::Invert: return vk::StencilOp::eInvert;
    case RHIStencilOperation::IncrementAndWrap: return vk::StencilOp::eIncrementAndWrap;
    case RHIStencilOperation::DecrementAndWrap: return vk::StencilOp::eDecrementAndWrap;
    }
    throw std::invalid_argument("Unsupported RHI stencil operation");
}

inline vk::StencilOpState ToVulkanType(const RHIStencilFaceState& state)
{
    return {
        .failOp = ToVulkanType(state.FailOperation),
        .passOp = ToVulkanType(state.PassOperation),
        .depthFailOp = ToVulkanType(state.DepthFailOperation),
        .compareOp = ToVulkanType(state.CompareOperation),
        .compareMask = state.CompareMask,
        .writeMask = state.WriteMask,
        .reference = state.Reference
    };
}

inline vk::PipelineDepthStencilStateCreateInfo ToVulkanType(const RHIDepthStates& depth, const RHIStencilState& stencil)
{
    return {
        .depthTestEnable = ToVulkanType(depth.DepthTestEnabled),
        .depthWriteEnable = ToVulkanType(depth.DepthWriteEnabled),
        .depthCompareOp = ToVulkanType(depth.DepthCompareOperation),
        .stencilTestEnable = ToVulkanType(stencil.StencilTestEnabled),
        .front = ToVulkanType(stencil.Front),
        .back = ToVulkanType(stencil.Back)
    };
}

inline vk::ClearColorValue ToVulkanClearColorValue(const Color4f& color)
{
    return {color.R, color.G, color.B, color.A};
}

inline vk::ImageLayout ToVulkanType(const RHIImageLayout layout)
{
    switch (layout) {
    case RHIImageLayout::Undefined:
        return vk::ImageLayout::eUndefined;
    case RHIImageLayout::ColorAttachment:
        return vk::ImageLayout::eColorAttachmentOptimal;
    case RHIImageLayout::DepthStencilAttachment:
        return vk::ImageLayout::eDepthStencilAttachmentOptimal;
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
    vk::PipelineStageFlags2 flags = {};
    if (HasAnyFlags(stageMask, RHIPipelineStateMask::ColorAttachmentOutput))
    {
        flags |= vk::PipelineStageFlagBits2::eColorAttachmentOutput;
    }
    if (HasAnyFlags(stageMask, RHIPipelineStateMask::BottomOfPipe))
    {
        flags |= vk::PipelineStageFlagBits2::eBottomOfPipe;
    }
    if (HasAnyFlags(stageMask, RHIPipelineStateMask::EarlyFragmentTests))
    {
        flags |= vk::PipelineStageFlagBits2::eEarlyFragmentTests;
    }
    if (HasAnyFlags(stageMask, RHIPipelineStateMask::LateFragmentTests))
    {
        flags |= vk::PipelineStageFlagBits2::eLateFragmentTests;
    }
    return flags;
}

inline vk::VertexInputRate ToVulkanType(const RHIVertexInputRate inputRate)
{
    switch (inputRate) {
    case RHIVertexInputRate::Vertex:
        return vk::VertexInputRate::eVertex;
    case RHIVertexInputRate::Instance:
        return vk::VertexInputRate::eInstance;
    }
    return vk::VertexInputRate::eVertex;
}

inline vk::Format ToVulkanType(const RHIFormat format)
{
    switch (format) {
    case RHIFormat::R32G32float:
        return vk::Format::eR32G32Sfloat;
    case RHIFormat::R32G32B32float:
        return vk::Format::eR32G32B32Sfloat;
    case RHIFormat::R32G32B32A32float:
        return vk::Format::eR32G32B32A32Sfloat;
    case RHIFormat::R32uint:
        return vk::Format::eR32Uint;
    case RHIFormat::D24S8:
        return vk::Format::eD24UnormS8Uint;
    case RHIFormat::D32S8:
        return vk::Format::eD32SfloatS8Uint;
    }
    return vk::Format::eR32Uint;
}

inline vk::ImageAspectFlags GetVulkanImageAspects(RHIFormat format)
{
    if (format == RHIFormat::D24S8 || format == RHIFormat::D32S8)
    {
        return vk::ImageAspectFlagBits::eDepth | vk::ImageAspectFlagBits::eStencil;
    }
    return vk::ImageAspectFlagBits::eColor;
}

inline vk::VertexInputBindingDescription ToVulkanType(const RHIVertexInputBindingDesc desc)
{
    return {
        .binding = desc.Binding,
        .stride = desc.Stride,
        .inputRate = ToVulkanType(desc.InputRate)
    };
}

inline vk::VertexInputAttributeDescription ToVulkanType(const RHIVertexInputAttributeDesc desc)
{
    return {
        .location = desc.Location,
        .binding = desc.Binding,
        .format = ToVulkanType(desc.Format),
        .offset = desc.Offset
    };
}

inline std::vector<vk::VertexInputAttributeDescription> ToVulkanType(const std::vector<RHIVertexInputAttributeDesc>& descs)
{
    std::vector<vk::VertexInputAttributeDescription> attributes;
    attributes.reserve(descs.size());
    for (const auto& desc : descs)
    {
        attributes.push_back(ToVulkanType(desc));
    }
    return attributes;
}

inline vk::BufferUsageFlags ToVulkanType(RHIBufferUsageMask usage)
{
    constexpr auto supportedUsage = RHIBufferUsageMask::VertexBuffer | RHIBufferUsageMask::IndexBuffer |
        RHIBufferUsageMask::StorageBuffer | RHIBufferUsageMask::UniformBuffer;
    if (usage == RHIBufferUsageMask::None || HasAnyFlags(usage, ~supportedUsage))
    {
        throw std::invalid_argument("Unsupported RHI buffer usage");
    }

    vk::BufferUsageFlags flags{};
    if (HasAnyFlags(usage, RHIBufferUsageMask::VertexBuffer))
    {
        flags |= vk::BufferUsageFlagBits::eVertexBuffer;
    }
    if (HasAnyFlags(usage, RHIBufferUsageMask::IndexBuffer))
    {
        flags |= vk::BufferUsageFlagBits::eIndexBuffer;
    }
    if (HasAnyFlags(usage, RHIBufferUsageMask::StorageBuffer))
    {
        flags |= vk::BufferUsageFlagBits::eStorageBuffer;
    }
    if (HasAnyFlags(usage, RHIBufferUsageMask::UniformBuffer))
    {
        flags |= vk::BufferUsageFlagBits::eUniformBuffer;
    }
    return flags;
}

inline vk::SharingMode ToVulkanType(const RHIBufferSharingMode sharingMode)
{
    switch (sharingMode)
    {
    case RHIBufferSharingMode::Exclusive:
        return vk::SharingMode::eExclusive;
    }
    throw std::invalid_argument("Unsupported RHI buffer sharing mode");
}

#endif
