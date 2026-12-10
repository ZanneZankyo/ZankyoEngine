#pragma once
#include "RHITypes.h"
#include <optional>
#include <string>
#include <vector>
#include <unordered_map>
#include "Renderer/Renderer.h"

class RHIBuffer;
class RHIFence;
class RHIShaderModule;
class RHIGraphicsPipeline;
class RHICommandBuffer;
class RHITexture;
class RHISemaphore;

class RHIOutput
{
public:
    static RHIOutput* Create();
};

constexpr int MAX_FRAMES_IN_FLIGHT = 2;

class RHI
{
public:
    RHI();
    virtual ~RHI();
    
    virtual RHIShaderModule* GetOrCreateShaderModule(std::string& spvFilePath, const RHIShaderType shaderType);
    virtual RHIShaderModule* GetOrCreateShaderModule(const std::vector<int8>& spvByteCode, const RHIShaderType shaderType) = 0;
    virtual RHIGraphicsPipeline* GetOrCreateGraphicsPipeline(const RHIGraphicsPipelineDesc& desc) = 0;
    virtual RHICommandBuffer* GetCommandBuffer(uint32 frameIndex) = 0;
    virtual size_t GetSwapChainTextureCount() = 0;
    virtual RHITexture* GetSwapChainTexture(uint32 index) = 0;
    virtual RHITexture* GetSwapChainDepthStencilTexture(uint32 index) = 0;
    virtual std::optional<uint32> GetNextSwapChainTexture(RHISemaphore* semaphore) = 0;
    virtual RHISemaphore* CreateSemaphore() = 0;
    virtual RHIFence* CreateFence() = 0;
    //virtual void Submit(RHICommandBuffer* commandBuffer) = 0;
    virtual void Submit(RHICommandBuffer* commandBuffer, RHISemaphore* PresentCompleteSemaphore,
        RHIFence* DrawFence, const uint32& SwapChainIndex) = 0;
    virtual void ResizeSwapChains() = 0;
    virtual RHIBuffer* CreateBuffer(const RHIBufferDesc& desc) = 0;
    virtual Vector2u GetFrameBufferSize() = 0;

    static RHI* GetInstance();
    
public:
    bool FramebufferResized = false;
protected:
    std::unordered_map<std::string, UniquePtr<RHIShaderModule>> VertexShaderModules;
    std::unordered_map<std::string, UniquePtr<RHIShaderModule>> PixelShaderModules;
    std::unordered_map<std::string, UniquePtr<RHIShaderModule>> ComputeShaderModules;
    std::unordered_multimap<std::string, UniquePtr<RHIGraphicsPipeline>> GraphicsPipelines;
};
