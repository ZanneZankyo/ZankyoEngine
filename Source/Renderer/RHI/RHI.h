#pragma once
#include "RHITypes.h"
#include <string>
#include <vector>
#include <unordered_map>

class RHIOutput;
class RHIShaderModule;
class RHIGraphicsPipeline;
class RHICommandBuffer;
class RHITexture;

class RHI
{
public:
    RHI();
    virtual ~RHI();
    
    virtual RHIOutput* CreateRHIOutput() = 0;
    virtual RHIShaderModule* CreateShaderModule(std::string& spvFilePath);
    virtual RHIShaderModule* CreateShaderModule(const std::vector<int8>& spvByteCode) = 0;
    virtual RHIGraphicsPipeline* CreateGraphicsPipeline(const RHIGraphicsPipelineDesc& desc) = 0;
    virtual RHICommandBuffer* GetCommandBuffer() = 0;
    virtual int GetSwapChainTextureCount() = 0;
    virtual RHITexture* GetSwapChainTexture(int index) = 0;
    
    static RHI* GetInstance();
    
    std::unordered_map<std::string, RHIShaderModule*> ShaderModules;
    std::unordered_map<std::string, RHIGraphicsPipeline*> GraphicsPipelines;
};
