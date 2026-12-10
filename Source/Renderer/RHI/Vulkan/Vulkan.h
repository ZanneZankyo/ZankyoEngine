#pragma once

#ifdef RHI_VULKAN

#include "VulkanIncludes.h"
#include "../RHI.h"
#include "VulkanTexture.h"

class RHIShaderModule;
class RHIGraphicsPipeline;
class VulkanBuffer;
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
    bool CreateSwapChain();
    void CreateCommandPool();
    void CreateCommandBuffers();
    void Submit(RHICommandBuffer* commandBuffer, RHISemaphore* PresentCompleteSemaphore,
        RHIFence* DrawFence, const uint32& SwapChainIndex) override;
    void ResizeSwapChains() override;
    void CleanUpSwapChains();
    void CleanUp();
    uint32_t FindMemoryType(uint32_t typeFilter, vk::MemoryPropertyFlags properties);
    
    RHIShaderModule* GetOrCreateShaderModule(const std::vector<int8>& spvByteCode, const RHIShaderType shaderType) override;
    RHIGraphicsPipeline* GetOrCreateGraphicsPipeline(const RHIGraphicsPipelineDesc& desc) override;
    RHISemaphore* CreateSemaphore() override;
    RHIFence* CreateFence() override;
    RHIBuffer* CreateBuffer(const RHIBufferDesc& desc) override;
    RHICommandBuffer* GetCommandBuffer(uint32 frameIndex) override;
    std::optional<uint32> GetNextSwapChainTexture(RHISemaphore* semaphore) override;
    Vector2u GetFrameBufferSize() override { return {SwapChainExtent.width, SwapChainExtent.height}; }

    vk::DescriptorSet GetBindlessSet() const { return *BindlessSet; }
    vk::DescriptorSetLayout GetFrameConstantsSetLayout() const { return *FrameConstantsSetLayout; }
    vk::PipelineLayout GetBindlessPipelineLayout() const { return *BindlessPipelineLayout; }
    
    static vk::SurfaceFormatKHR ChooseSwapSurfaceFormat(std::vector<vk::SurfaceFormatKHR> const& availableFormats);
    static vk::PresentModeKHR ChooseSwapPresentMode(std::vector<vk::PresentModeKHR> const& availablePresentModes);
    static vk::Extent2D ChooseSwapExtent(vk::SurfaceCapabilitiesKHR const& capabilities);
    static uint32_t ChooseSwapMinImageCount(vk::SurfaceCapabilitiesKHR const& surfaceCapabilities);
    
    static Vulkan* GetInstance();
    
    vk::raii::Device& GetLogicalDevice() { return LogicalDevice; };
    size_t GetSwapChainTextureCount() override { return SwapChainImages.size(); };
    RHITexture* GetSwapChainTexture(uint32 index) override { return &SwapChainImages[index]; }
    RHITexture* GetSwapChainDepthStencilTexture(uint32 index) override { return &SwapChainDepthStencilTextures[index]; }

private:
    friend class VulkanBuffer;
    friend class VulkanCommandBuffer;

    struct RetiredBuffer
    {
        uint32 Index;
        vk::raii::DeviceMemory Memory;
        vk::raii::Buffer Buffer;
    };

    void CreateBindlessResources();
    VulkanTexture CreateSwapChainDepthStencilTexture(vk::Extent2D extent);
    std::optional<vk::BlendOp> GetAdvancedBlendOperation(const RHIBlendStates& states, bool dynamic) const;
    uint32 RegisterBindlessBuffer(vk::Buffer buffer, vk::DeviceSize size);
    void RetireBindlessBuffer(uint32 index, vk::raii::DeviceMemory&& memory, vk::raii::Buffer&& buffer) noexcept;
    void ReleaseCompletedBuffers() noexcept;

private:
    vk::raii::Context Context;
    vk::raii::Instance Instance = nullptr;
    vk::raii::PhysicalDevice PhysicalDevice = nullptr;
    uint32_t QueueIndex = ~0;
    vk::raii::Device LogicalDevice = nullptr;
    vk::raii::Queue GraphicsQueue = nullptr;
    bool DynamicBlendSupported = false;
    bool AdvancedBlendSupported = false;
    bool DynamicAdvancedBlendSupported = false;
    bool AdvancedBlendMinusSupported = false;
    vk::raii::DescriptorSetLayout BindlessSetLayout = nullptr;
    vk::raii::DescriptorPool BindlessPool = nullptr;
    vk::raii::DescriptorSet BindlessSet = nullptr;
    vk::raii::DescriptorSetLayout FrameConstantsSetLayout = nullptr;
    vk::raii::PipelineLayout BindlessPipelineLayout = nullptr;
    std::vector<uint32> FreeBindlessBufferIndices;
    std::vector<RetiredBuffer> RetiredBindlessBuffers;
    size_t RetiredBufferCountAtSubmit = 0;
    vk::DeviceSize MaxBindlessBufferRange = 0;
    vk::raii::SurfaceKHR Surface = nullptr;
    vk::Extent2D SwapChainExtent = {};
    vk::SurfaceFormatKHR SwapChainSurfaceFormat = {};
    RHIFormat SwapChainDepthStencilFormat = RHIFormat::D24S8;
    vk::raii::SwapchainKHR SwapChain = nullptr;
    std::vector<VulkanTexture> SwapChainImages;
    std::vector<VulkanTexture> SwapChainDepthStencilTextures;
    std::vector<vk::raii::Semaphore> RenderFinishedSemaphores;
    vk::raii::CommandPool CommandPool = nullptr;
    VulkanCommandBuffer* CommandBuffer = nullptr;
    std::vector<UniquePtr<VulkanCommandBuffer>> CommandBuffers;
    
    std::vector<const char *> requiredDeviceExtension = { vk::KHRSwapchainExtensionName };
};

#endif