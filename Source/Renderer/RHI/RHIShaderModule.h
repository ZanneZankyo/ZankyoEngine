#pragma once

#include <string>

#include "RHITypes.h"

enum RHIShaderStage : uint8
{
    VertexShader,
    PixelShader,
};

class RHIShaderModule
{
public:
    virtual ~RHIShaderModule() = default;
    
    static RHIShaderModule* GetOrCreate(std::string& spvFilePath, RHIShaderType shaderType);
private:
    friend class RHI;

    std::string spvFilePath;
};

inline RHIShaderModule* RHIShaderModule::GetOrCreate(std::string& spvFilePath, RHIShaderType shaderType)
{
    RHI* rhi = RHI::GetInstance();
    return rhi->GetOrCreateShaderModule(spvFilePath, shaderType);
}