#pragma once

#include <vector>

#include "EngineCore.h"
#include "Math/AABB.h"
#include "ShaderDefines.slangh"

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

    bool operator==(const RHIBlendStates&) const = default;
};

enum class RHICompareOperation : uint8
{
    Never,
    Less,
    Equal,
    LessOrEqual,
    Greater,
    NotEqual,
    GreaterOrEqual,
    Always,
};

enum class RHIStencilOperation : uint8
{
    Keep,
    Zero,
    Replace,
    IncrementAndClamp,
    DecrementAndClamp,
    Invert,
    IncrementAndWrap,
    DecrementAndWrap,
};

struct RHIStencilFaceState
{
    RHIStencilOperation FailOperation = RHIStencilOperation::Keep;
    RHIStencilOperation PassOperation = RHIStencilOperation::Keep;
    RHIStencilOperation DepthFailOperation = RHIStencilOperation::Keep;
    RHICompareOperation CompareOperation = RHICompareOperation::Always;
    uint32 CompareMask = 0xff;
    uint32 WriteMask = 0xff;
    uint32 Reference = 0;

    bool operator==(const RHIStencilFaceState&) const = default;
};

struct RHIDepthStates
{
    bool DepthTestEnabled = false;
    bool DepthWriteEnabled = false;
    RHICompareOperation DepthCompareOperation = RHICompareOperation::Less;

    static constexpr RHIDepthStates ForOpaqueDraw() noexcept
    {
        return {
            .DepthTestEnabled = true,
            .DepthWriteEnabled = true,
            .DepthCompareOperation = RHICompareOperation::Less
        };
    }

    static constexpr RHIDepthStates ForTransparentDraw() noexcept
    {
        return {
            .DepthTestEnabled = true,
            .DepthWriteEnabled = false,
            .DepthCompareOperation = RHICompareOperation::LessOrEqual
        };
    }

    static constexpr RHIDepthStates ForOverlay() noexcept
    {
        return {
            .DepthTestEnabled = false,
            .DepthWriteEnabled = false,
            .DepthCompareOperation = RHICompareOperation::Always
        };
    }

    bool operator==(const RHIDepthStates&) const = default;
};

struct RHIStencilState
{
    bool StencilTestEnabled = false;
    RHIStencilFaceState Front;
    RHIStencilFaceState Back;

    bool operator==(const RHIStencilState&) const = default;
};

struct RHIDepthStencilClearValue
{
    float Depth = ShaderDefines::DepthFar;
    uint32 Stencil = 0;
};

enum class RHIDynamicStatesUseMask : uint8
{
    PrimitiveTopology = 1 << 0,
    PolygonMode = 1 << 1,
    CullMode = 1 << 2,
    FrontFace = 1 << 3,
    BlendStates = 1 << 4,
    DepthStates = 1 << 5,
    StencilState = 1 << 6,
};
MAKE_ENUM_FLAGS(RHIDynamicStatesUseMask);

struct RHIDynamicStates
{
    RHIPrimitiveTopology PrimitiveTopology = RHIPrimitiveTopology::TriangleList;
    RHIPolygonMode PolygonMode = RHIPolygonMode::Fill;
    RHICullMode CullMode = RHICullMode::Back;
    RHIFrontFace FrontFace = RHIFrontFace::CounterClockwise;
    AABB2i Viewport;
    AABB2i Sessior;
    float Near = ShaderDefines::DepthNear;
    float Far = ShaderDefines::DepthFar;
    RHIBlendStates BlendStates;
    RHIDepthStates DepthStates;
    RHIStencilState StencilState;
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
    D32S8,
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
    bool UseDynamicDepthStencilStates = false;
    bool UseDynamicBlendStates = false;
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
    EarlyFragmentTests = 1 << 2,
    LateFragmentTests = 1 << 3,
};
MAKE_ENUM_FLAGS(RHIPipelineStateMask);

enum class RHIShaderType : uint8
{
    Vertex,
    Pixel,
    Compute
};

enum class RHIBufferUsageMask : uint8
{
    None = 0,
    VertexBuffer = 1 << 0,
    IndexBuffer = 1 << 1,
    StorageBuffer = 1 << 2,
    UniformBuffer = 1 << 3,
};
MAKE_ENUM_FLAGS(RHIBufferUsageMask);

enum class RHIBufferSharingMode : uint8
{
    Exclusive,
};

struct RHIBufferDesc
{
    uint32 ByteSize = 0;
    RHIBufferUsageMask Usage = RHIBufferUsageMask::StorageBuffer;
    RHIBufferSharingMode SharingMode = RHIBufferSharingMode::Exclusive;
};

#include "ShaderTypes.slangh"
