#include "BindlessData.slangh"

struct VSOutput {
    float3 color;
    float4 position : SV_Position;
};

[shader("vertex")]
VSOutput MainVS(uint vertexIndex : SV_VertexID, uint instanceIndex : SV_InstanceID) {
    const RHIPackedVertex vertex = LoadVertex2(vertexIndex);
    const uint buffer = NonUniformResourceIndex(gDrawResources.InstanceBufferIndex);
    const uint offset = instanceIndex * 64;
    const float4x4 localToClip = float4x4(
        asfloat(gBuffers[buffer].Load4(offset)),
        asfloat(gBuffers[buffer].Load4(offset + 16)),
        asfloat(gBuffers[buffer].Load4(offset + 32)),
        asfloat(gBuffers[buffer].Load4(offset + 48))
    );
    VSOutput output;
    output.position = mul(float4(vertex.Position, 1.0), localToClip);
    output.color = vertex.Color;
    return output;
}

[shader("fragment")]
float4 MainPS(VSOutput vertexInput) : SV_Target
{
    float3 color = vertexInput.color;
    return float4(color, 1.0);
}