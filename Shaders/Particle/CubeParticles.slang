#include "CubeFaces.slangh"

struct VSOutput
{
    float4 Position : SV_Position;
    //nointerpolation float3 Normal;
    nointerpolation float3 Color;
};

[shader("vertex")]
VSOutput MainVS(uint vertexIndex : SV_VertexID, uint instanceIndex : SV_InstanceID)
{
    const InstanceData data = LoadInstanceData(instanceIndex);
    VSOutput output;
    float3 normal;
    TransformCameraFacingCubeVertex(vertexIndex, data, output.Position, normal);
    output.Color = UnpackColor(LoadInstanceCustomData(instanceIndex)).rgb;
    return output;
}

[shader("fragment")]
float4 MainPS(VSOutput vertexInput) : SV_Target
{
    float3 color = vertexInput.Color;
    return float4(color, 1.0);
}
