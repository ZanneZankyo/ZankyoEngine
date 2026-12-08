#include "Bindless.slangh"

struct VSOutput
{
    float4 Position : SV_Position;
    float3 Color;
};

[shader("vertex")]
VSOutput MainVS(uint vertexIndex : SV_VertexID) {
    const RHIPackedVertex vertex = LoadVertex(vertexIndex);
    VSOutput output;
    output.Position = float4(vertex.Position, 1.0);
    output.Color = vertex.Color;
    return output;
}

[shader("fragment")]
float4 MainPS(VSOutput vertexInput) : SV_Target
{
    float3 color = vertexInput.Color;
    return float4(color, 1.0);
}