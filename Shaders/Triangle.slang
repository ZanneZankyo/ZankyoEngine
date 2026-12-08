#include "BindlessData.slangh"

struct VSOutput
{
    float4 Position : SV_Position;
    float3 Color;
};

[shader("vertex")]
VSOutput MainVS(uint vertexIndex : SV_VertexID) { 
    VSOutput output;
    output.Position = float4(LoadVertex(vertexIndex), 1.0);
    output.Color = LoadColor(vertexIndex);
    return output;
}

[shader("fragment")]
float4 MainPS(VSOutput vertexInput) : SV_Target
{
    float3 color = vertexInput.Color;
    return float4(color, 1.0);
}