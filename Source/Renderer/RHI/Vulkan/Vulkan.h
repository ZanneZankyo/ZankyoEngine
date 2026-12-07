#pragma once

#ifdef RHI_VULKAN

#include "VulkanIncludes.h"
#include "../RHI.h"
#include "VulkanTexture.h"

class RHIShaderModule;
class RHIGraphicsPipeline;
class VulkanCommandBuffer;

class Vulkan final : public RHI
{
public:
    Vulkan();
    ~Vulkan() override;
    void CreateRHIInstance();
    void CreateSurface();
    bool IsDeviceSuitable(vk::raii::PhysicalDevice const& physicalDevice) const;
    void PickPhysicalDevice();
    void CreateLogicalDevice();
    void CreateSwapChain();
    void CreateImageViews();
    RHIShaderModule* CreateShaderModule(const std::vector<int8>& spvByteCode, const RHIShaderType shaderType) override;
    RHIGraphicsPipeline* CreateGraphicsPipeline(const RHIGraphicsPipelineDesc& desc) override;
    void CreateCommandPool();
    void CreateCommandBuffer();
    RHISemaphore* CreateSemaphore() override;
    RHIFence* CreateFence() override;
    void Submit(RHICommandBuffer* commandBuffer) override;
    void Submit(RHICommandBuffer* commandBuffer, RHISemaphore* PresentCompleteSemaphore,
        RHISemaphore* RenderFinishedSemaphore, RHIFence* DrawFence, const uint32& SwapChainIndex) override;

    static vk::SurfaceFormatKHR ChooseSwapSurfaceFormat(std::vector<vk::SurfaceFormatKHR> const& availableFormats);
    static vk::PresentModeKHR ChooseSwapPresentMode(std::vector<vk::PresentModeKHR> const& availablePresentModes);
    static vk::Extent2D ChooseSwapExtent(vk::SurfaceCapabilitiesKHR const& capabilities);
    static uint32_t ChooseSwapMinImageCount(vk::SurfaceCapabilitiesKHR const& surfaceCapabilities);
    
    static Vulkan* GetInstance();
    
    vk::raii::Device& GetLogicalDevice() { return LogicalDevice; };
    RHICommandBuffer* GetCommandBuffer() override;
    size_t GetSwapChainTextureCount() override { return SwapChainImages.size(); };
    RHITexture* GetSwapChainTexture(int index) override { return &SwapChainImages[index]; }
    vk::raii::ImageView& GetSwapChainView(uint32 index) { return SwapChainImageViews[index]; }
    uint32 GetNextSwapChainTexture(RHISemaphore* semaphore) override;

    RHIOutput* CreateRHIOutput();
    

private:
    vk::raii::Context Context;
    vk::raii::Instance Instance = nullptr;
    vk::raii::PhysicalDevice PhysicalDevice = nullptr;
    uint32_t QueueIndex = ~0;
    vk::raii::Device LogicalDevice = nullptr;
    vk::raii::Queue GraphicsQueue = nullptr;
    vk::raii::SurfaceKHR Surface = nullptr;
    vk::Extent2D SwapChainExtent = {};
    vk::SurfaceFormatKHR SwapChainSurfaceFormat = {};
    vk::raii::SwapchainKHR SwapChain = nullptr;
    std::vector<VulkanTexture> SwapChainImages;
    std::vector<vk::raii::ImageView> SwapChainImageViews;
    vk::raii::CommandPool CommandPool = nullptr;
    VulkanCommandBuffer* CommandBuffer = nullptr;
    
    std::vector<const char *> requiredDeviceExtension = { vk::KHRSwapchainExtensionName };
};

#endif