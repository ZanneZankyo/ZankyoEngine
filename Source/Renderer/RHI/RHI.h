#pragma once
#include "RHITypes.h"
#include <string>
#include <vector>
#include <unordered_map>
#include "Renderer/Renderer.h"

class RHIFence;
class RHIOutput;
class RHIShaderModule;
class RHIGraphicsPipeline;
class RHICommandBuffer;
class RHITexture;
class RHISemaphore;

class RHI
{
public:
    RHI();
    virtual ~RHI();
    
    virtual RHIOutput* CreateRHIOutput() = 0;
    virtual RHIShaderModule* CreateShaderModule(std::string& spvFilePath, const RHIShaderType shaderType);
    virtual RHIShaderModule* CreateShaderModule(const std::vector<int8>& spvByteCode, const RHIShaderType shaderType) = 0;
    virtual RHIGraphicsPipeline* CreateGraphicsPipeline(const RHIGraphicsPipelineDesc& desc) = 0;
    virtual RHICommandBuffer* GetCommandBuffer() = 0;
    virtual size_t GetSwapChainTextureCount() = 0;
    virtual RHITexture* GetSwapChainTexture(int index) = 0;
    virtual uint32 GetNextSwapChainTexture(RHISemaphore* semaphore) = 0;
    virtual RHISemaphore* CreateSemaphore() = 0;
    virtual RHIFence* CreateFence() = 0;
    virtual void Submit(RHICommandBuffer* commandBuffer) = 0;
    virtual void Submit(RHICommandBuffer* commandBuffer, RHISemaphore* PresentCompleteSemaphore, RHISemaphore* RenderFinishedSemaphore, RHIFence* DrawFence, const uint32& SwapChainIndex) = 0;

    static RHI* GetInstance();
    
    std::unordered_map<std::string, RHIShaderModule*> VertexShaderModules;
    std::unordered_map<std::string, RHIShaderModule*> PixelShaderModules;
    std::unordered_map<std::string, RHIShaderModule*> ComputeShaderModules;
    std::unordered_map<std::string, RHIGraphicsPipeline*> GraphicsPipelines;
};
