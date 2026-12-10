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
#define SLANG_DEFAULT_MINUS_ONE_UINT = ~uint{0}
#define SLANG_DEFAULT_ZERO_FLOAT = 0.f
#define SLANG_ROW_MAJOR
#define SLANG_ALIGNAS(n) alignas(n)
#else

#define SLANG_PUBLIC public
#define SLANG_NAMESPACE_BEGIN
#define SLANG_NAMESPACE_END
#define SLANG_DEFAULT_MINUS_ONE_UINT
#define SLANG_DEFAULT_ZERO_FLOAT
#define SLANG_ROW_MAJOR row_major
#define SLANG_ALIGNAS(n)
#endif

SLANG_NAMESPACE_BEGIN

SLANG_PUBLIC struct InstanceData
{
    float3 WorldPosition;
    float UniformScale;
    float4 Quaternion;
};

SLANG_PUBLIC struct RHIDrawResources
{
    uint VertexBufferIndex SLANG_DEFAULT_MINUS_ONE_UINT;
    uint IndexBufferIndex SLANG_DEFAULT_MINUS_ONE_UINT;
    uint ColorBufferIndex SLANG_DEFAULT_MINUS_ONE_UINT;
    uint InstanceBufferIndex SLANG_DEFAULT_MINUS_ONE_UINT;
    uint InstanceCustomDataBufferIndex SLANG_DEFAULT_MINUS_ONE_UINT;
};

SLANG_PUBLIC struct SLANG_ALIGNAS(16) FrameConstants
{
    SLANG_ROW_MAJOR
    float4x4 ViewProjMatrix;
    
    float3 CameraPosition;
    float Time SLANG_DEFAULT_ZERO_FLOAT;
    //float DeltaTime SLANG_DEFAULT_ZERO_FLOAT;
    // float4x4 ScreenToWorld;
    //uint     visibleInstanceBufferIndex;
};

SLANG_NAMESPACE_END

#endif // SHADER_TYPES_H
