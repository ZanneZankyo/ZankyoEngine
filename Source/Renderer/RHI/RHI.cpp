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

RHIShaderModule* RHI::CreateShaderModule(std::string& spvFilePath, const RHIShaderType shaderType)
{
    std::unordered_map<std::string, RHIShaderModule*>* shaderLibrary = nullptr;
    switch (shaderType) {
    case RHIShaderType::Vertex:
        shaderLibrary = &VertexShaderModules;
        break;
    case RHIShaderType::Pixel:
        shaderLibrary = &PixelShaderModules;
        break;
    case RHIShaderType::Compute:
        shaderLibrary = &ComputeShaderModules;
        break;
    default:
        throw std::runtime_error("RHI::CreateShaderModule - undefined shaderType!");
    }
    auto found = shaderLibrary->find(spvFilePath);
    if (found != shaderLibrary->end())
    {
        return found->second;
    }
    else
    {
        auto byteCode = File::ReadFileToBuffer(spvFilePath);
        RHIShaderModule* shaderModule = CreateShaderModule(byteCode, shaderType);
        (*shaderLibrary)[spvFilePath] = shaderModule;
        shaderModule->spvFilePath = spvFilePath;
        return shaderModule;
    }
}

RHI* RHI::GetInstance()
{
    return sRHIInstance;
}
