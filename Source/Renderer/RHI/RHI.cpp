#include "RHI.h"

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

RHIShaderModule* RHI::CreateShaderModule(const std::string& spvFilePath)
{
    auto byteCode = File::ReadFileToBuffer(spvFilePath);
    return CreateShaderModule(byteCode);
}

RHI* RHI::GetInstance()
{
    return sRHIInstance;
}
