#include "BindlessData.slangh"

struct VSOutput {
    float3 color;
    float4 position : SV_Position;
};

[shader("vertex")]
VSOutput MainVS(uint vertexIndex : SV_VertexID, uint instanceIndex : SV_InstanceID) {

    VSOutput output;
    output.position = float4(LoadVertex(vertexIndex), 1.0);
    output.color = LoadColor(vertexIndex);
    return output;
}

[shader("fragment")]
float4 MainPS(VSOutput vertexInput) : SV_Target
{
    float3 color = vertexInput.color;
    return float4(color, 1.0);
}