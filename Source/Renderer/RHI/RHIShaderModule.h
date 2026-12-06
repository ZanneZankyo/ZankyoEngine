#pragma once
#include "EngineCore.h"

enum RHIShaderStage : uint8
{
    VertexShader,
    PixelShader,
};

class RHIShaderModule
{
public:
    std::string spvFilePath;
};