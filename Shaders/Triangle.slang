static float2 positions[3] = float2[](
    float2(0.5, 0.5),
    float2(0.0, -0.5),
    float2(-0.5, 0.5)
);

static float3 colors[3] = float3[](
    float3(1.0, 0.0, 0.0),
    float3(0.0, 1.0, 0.0),
    float3(0.0, 0.0, 1.0)
);

struct OutputVS {
    float3 color;
    float4 position : SV_Position;
};

[shader("vertex")]
OutputVS MainVS(uint vertexIndex : SV_VertexID) {
    OutputVS output;
    output.position = float4(positions[vertexIndex], 0.0, 1.0);
    output.color = colors[vertexIndex];
    return output;
}

[shader("fragment")]
float4 MainPS(OutputVS vertexInput) : SV_Target
{
    float3 color = vertexInput.color;
    return float4(color, 1.0);
}