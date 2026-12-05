#pragma once
#include "EngineCore.h"
#include <string>
#include <vector>

class RHIOutput;
class RHIShaderModule;

class RHI
{
public:
    RHI();
    virtual ~RHI();
    
    virtual RHIOutput* CreateRHIOutput() = 0;
    virtual RHIShaderModule* CreateShaderModule(const std::string& spvFilePath);
    virtual RHIShaderModule* CreateShaderModule(const std::vector<int8>& spvByteCode) = 0;
    
    static RHI* GetInstance();
};
