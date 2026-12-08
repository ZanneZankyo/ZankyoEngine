#ifndef SHADER_TYPES_H
#define SHADER_TYPES_H

#ifdef __cplusplus

#include "Math/Matrix.h"

using float2 = Vector2f;
using float3 = Vector3f;
using float4 = Vector4f;
using int2  = Vector2i;
using int3  = Vector3i;
using int4  = Vector4i;
using uint   = uint32;
using uint2  = Vector2i;
using uint3  = Vector3i;
using uint4  = Vector4i;
using float4x4 = Matrix4f;

#define SLANG_PUBLIC
#define SLANG_NAMESPACE_BEGIN namespace ShaderTypes {
#define SLANG_NAMESPACE_END   }
#define SLANG_DEFAULT_MINUS_ONE = ~uint{0}
#else

#define SLANG_PUBLIC public
#define SLANG_NAMESPACE_BEGIN
#define SLANG_NAMESPACE_END
#define SLANG_DEFAULT_MINUS_ONE
#endif

SLANG_NAMESPACE_BEGIN

SLANG_PUBLIC struct InstanceData
{
    float4x4 WorldMatrix;
    float4x4 PrevWorldMatrix;

    uint VertexBufferIndex;
    uint IndexBufferIndex;
    uint VertexOffset;
    uint IndexOffset;

    //uint materialIndex;
    //uint flags;
    //uint2 _padding;
};

SLANG_PUBLIC struct FrameConstants
{
    float4x4 ViewProjMatrix;
    //float3   cameraPosition;
    //float    time;
    //uint     instanceBufferIndex;
    //uint     visibleInstanceBufferIndex;
    //uint2    _padding;
};

SLANG_PUBLIC struct RHIDrawResources
{
    uint VertexBufferIndex SLANG_DEFAULT_MINUS_ONE;
    uint IndexBufferIndex SLANG_DEFAULT_MINUS_ONE;
    uint InstanceBufferIndex SLANG_DEFAULT_MINUS_ONE;
    uint ColorBufferIndex SLANG_DEFAULT_MINUS_ONE;
};

SLANG_NAMESPACE_END

#endif // SHADER_TYPES_H
