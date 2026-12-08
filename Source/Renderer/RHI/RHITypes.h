#pragma once

#include <vector>

#include "EngineCore.h"
#include "Math/AABB.h"

enum class RHIPrimitiveTopology : uint8
{
    PointList,
    LineList,
    LineStrip,
    TriangleList,
    TriangleStrip
};

enum class RHIPolygonMode : uint8
{
    Fill,
    Line,
    Point
};

enum class RHICullMode : uint8
{
    None,
    Front,
    Back,
    FrontAndBack
};

enum class RHIFrontFace : uint8
{
    Clockwise,
    CounterClockwise
};

enum class RHIMultiSamplingMethod : uint8
{
    None,
    MSAA2x,
    MSAA4x,
    MSAA8x
};

enum class RHIBlendFactor : uint8
{
    SrcColor,
    OneMinusSrcColor,
    SrcAlpha,
    OneMinusSrcAlpha,
    DstColor,
    OneMinusDstColor,
    DstAlpha,
    OneMinusDestAlpha,
    One,
    Zero
};

enum class RHIBlendOperation : uint8
{
    Add,
    Multiply,
    Minus,
    Min,
    Max
};

enum class RHIColorMask : uint8
{
    Red     = 1 << 0,
    Green   = 1 << 1,
    Blue    = 1 << 2,
    Alpha   = 1 << 3,
};
MAKE_ENUM_FLAGS(RHIColorMask);

class RHIShaderModule;

struct RHIBlendStates
{
    bool BlendStateEnabled = false;
    RHIBlendFactor SrcColorBlendFactor = RHIBlendFactor::SrcAlpha;
    RHIBlendFactor DstColorBlendFactor = RHIBlendFactor::OneMinusDestAlpha;
    RHIBlendOperation ColorBlendOperation = RHIBlendOperation::Add;
    RHIBlendFactor SrcAlphaBlendFactor = RHIBlendFactor::One;
    RHIBlendFactor DstAlphaBlendFactor = RHIBlendFactor::Zero;
    RHIBlendOperation AlphaBlendOperation = RHIBlendOperation::Add;
    RHIColorMask ColorWriteMask = RHIColorMask::Red | RHIColorMask::Green | RHIColorMask::Blue | RHIColorMask::Alpha;
};

struct RHIDynamicStates
{
    RHIPrimitiveTopology PrimitiveTopology = RHIPrimitiveTopology::TriangleList;
    RHIPolygonMode PolygonMode = RHIPolygonMode::Fill;
    RHICullMode CullMode = RHICullMode::Back;
    RHIFrontFace FrontFace = RHIFrontFace::CounterClockwise;
    AABB2i Viewport;
    AABB2i Sessior;
    float Near = 0.f;
    float Far = 1.f;
    bool EnableBlend = false;
    RHIBlendStates BlendStates;
    RHIColorMask ColorWriteMask = BlendStates.ColorWriteMask;
};

enum class RHIVertexInputRate : uint8
{
    Vertex,
    Instance
};

enum class RHIFormat : uint8
{
    R32G32float,
    R32G32B32float,
    R32G32B32A32float,
    R32uint,
    D24S8,
};

struct RHIVertexInputBindingDesc
{
    uint32 Binding = 0;
    uint32 Stride = 0;
    RHIVertexInputRate InputRate = RHIVertexInputRate::Vertex;
};

struct RHIVertexInputAttributeDesc
{
    uint32 Location = 0;
    uint32 Binding = 0;
    RHIFormat Format = RHIFormat::R32G32B32float;
    uint32 Offset = 0;
};

struct RHIGraphicsPipelineDesc
{
    std::string Name;
    RHIShaderModule* VertexShader = nullptr;
    RHIShaderModule* PixelShader = nullptr;
    RHIShaderModule* ComputeShader = nullptr;
    RHIMultiSamplingMethod MultiSamplingMethod;
    
    RHIDynamicStates DynamicStates;
    
    RHIVertexInputBindingDesc VertexInputBindingDesc;
    std::vector<RHIVertexInputAttributeDesc> VertexInputAttributeDescs;
};

enum class RHIImageLayout : uint8
{
    Undefined,
    ColorAttachment,
    DepthStencilAttachment,
    PresentSrc,
};

enum class RHIAccessMask : uint8
{
    None = 0,
    ColorAttachmentWrite = 1 << 0,
    ColorAttachmentRead = 1 << 1,
    DepthStencilAttachmentWrite = 1 << 2,
    DepthStencilAttachmentRead = 1 << 3,
};
MAKE_ENUM_FLAGS(RHIAccessMask);

enum class RHIPipelineStateMask : uint8
{
    None = 0,
    ColorAttachmentOutput = 1 << 0,
    BottomOfPipe = 1 << 1,
};
MAKE_ENUM_FLAGS(RHIPipelineStateMask);

enum class RHIShaderType : uint8
{
    Vertex,
    Pixel,
    Compute
};

enum class RHIBufferUsage : uint8
{
    VertexBuffer,
    IndexBuffer,
    StorageBuffer,
};

enum class RHIBufferSharingMode : uint8
{
    Exclusive,
};

struct RHIBufferDesc
{
    uint32 ByteSize = 0;
    RHIBufferUsage Usage = RHIBufferUsage::VertexBuffer;
    RHIBufferSharingMode SharingMode = RHIBufferSharingMode::Exclusive;
};

#include "ShaderTypes.h"