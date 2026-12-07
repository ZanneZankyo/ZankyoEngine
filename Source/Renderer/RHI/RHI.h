#pragma once
#include "RHITypes.h"
#include <optional>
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

constexpr int MAX_FRAMES_IN_FLIGHT = 2;

class RHI
{
public:
    RHI();
    virtual ~RHI();
    
    virtual RHIOutput* CreateRHIOutput() = 0;
    virtual RHIShaderModule* CreateShaderModule(std::string& spvFilePath, const RHIShaderType shaderType);
    virtual RHIShaderModule* CreateShaderModule(const std::vector<int8>& spvByteCode, const RHIShaderType shaderType) = 0;
    virtual RHIGraphicsPipeline* CreateGraphicsPipeline(const RHIGraphicsPipelineDesc& desc) = 0;
    virtual RHICommandBuffer* GetCommandBuffer(uint32 frameIndex) = 0;
    virtual size_t GetSwapChainTextureCount() = 0;
    virtual RHITexture* GetSwapChainTexture(uint32 index) = 0;
    virtual std::optional<uint32> GetNextSwapChainTexture(RHISemaphore* semaphore) = 0;
    virtual RHISemaphore* CreateSemaphore() = 0;
    virtual RHIFence* CreateFence() = 0;
    //virtual void Submit(RHICommandBuffer* commandBuffer) = 0;
    virtual void Submit(RHICommandBuffer* commandBuffer, RHISemaphore* PresentCompleteSemaphore,
        RHIFence* DrawFence, const uint32& SwapChainIndex) = 0;
    virtual void ResizeSwapChains() = 0;

    static RHI* GetInstance();
    
public:
    bool FramebufferResized = false;
protected:
    std::unordered_map<std::string, RHIShaderModule*> VertexShaderModules;
    std::unordered_map<std::string, RHIShaderModule*> PixelShaderModules;
    std::unordered_map<std::string, RHIShaderModule*> ComputeShaderModules;
    std::unordered_map<std::string, RHIGraphicsPipeline*> GraphicsPipelines;
};
