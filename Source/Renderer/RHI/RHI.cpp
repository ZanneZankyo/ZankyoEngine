#include "RHI.h"

#include "RHIShaderModule.h"
#include "Engine/File.h"

namespace
{
    RHI* sRHIInstance = nullptr;
}

RHI::RHI()
{
    if (sRHIInstance == nullptr)
    {
        sRHIInstance = this;
    }
}

RHI::~RHI()
{
    if (sRHIInstance == this)
    {
        sRHIInstance = nullptr;
    }
}

RHIShaderModule* RHI::CreateShaderModule(std::string& spvFilePath)
{
    auto found = ShaderModules.find(spvFilePath);
    if (found != ShaderModules.end())
    {
        return found->second;
    }
    else
    {
        auto byteCode = File::ReadFileToBuffer(spvFilePath);
        RHIShaderModule* shaderModule = CreateShaderModule(byteCode);
        ShaderModules[spvFilePath] = shaderModule;
        shaderModule->spvFilePath = std::move(spvFilePath);
        return shaderModule;
    }
}

RHI* RHI::GetInstance()
{
    return sRHIInstance;
}
