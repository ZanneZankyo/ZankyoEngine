#include "ShaderGlobals.slangh"

struct VSOutput
{
    float4 Position : SV_Position;
    float3 Color;
};

static float gGridSize = 1000.f;

[shader("vertex")]
VSOutput MainVS(uint vertexIndex : SV_VertexID, uint instanceIndex : SV_InstanceID) 
{
    InstanceData data = LoadInstanceData(instanceIndex);
    float3 position = LoadVertex(vertexIndex); 
    float3 worldPosition = position + data.WorldPosition;
    float3 clipPosition = worldPosition;
    clipPosition.xy = ((clipPosition.xy / gGridSize) - float2(0.5f, 0.5f)) * 2.f;
    VSOutput output;
    output.Position = float4(clipPosition, 1.0);
    output.Color = LoadColor(vertexIndex);
    return output;
}

[shader("fragment")]
float4 MainPS(VSOutput vertexInput) : SV_Target
{
    float3 color = vertexInput.Color;
    return float4(color, 1.0);
}