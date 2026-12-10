#include "ShaderGlobals.slangh"

struct VSOutput
{
    float4 Position : SV_Position;
    //float3 Color;
};

[shader("vertex")]
VSOutput MainVS(uint vertexIndex : SV_VertexID, uint instanceIndex : SV_InstanceID)
{
    const InstanceData data = LoadInstanceData(instanceIndex);
    const float3 localPosition = LoadVertex(vertexIndex);
    const float3 scaledPosition = localPosition * data.UniformScale;
    const float3 twiceCross = 2.f * cross(data.Quaternion.xyz, scaledPosition);
    const float3 rotatedPosition = scaledPosition + data.Quaternion.w * twiceCross
        + cross(data.Quaternion.xyz, twiceCross);
    const float3 worldPosition = rotatedPosition + data.WorldPosition;
    const float4 clipPosition = mul(float4(worldPosition, 1.f), gFrameConstants.ViewProjMatrix);

    VSOutput output;
    output.Position = clipPosition;
    //output.Color = float3(1.f,1.f,1.f);//LoadColor(vertexIndex);
    return output;
}

[shader("fragment")]
float4 MainPS(VSOutput vertexInput) : SV_Target
{
    float3 color = float3(1.f,1.f,1.f);//vertexInput.Color;
    return float4(color, 1.0);
}