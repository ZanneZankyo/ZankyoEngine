#pragma once
#include "../RHI.h"

#include "VulkanIncludes.h"

class RHIShaderModule;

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
    RHIShaderModule* CreateShaderModule(const std::vector<int8>& spvByteCode) override;
    
    static vk::SurfaceFormatKHR ChooseSwapSurfaceFormat(std::vector<vk::SurfaceFormatKHR> const& availableFormats);
    static vk::PresentModeKHR ChooseSwapPresentMode(std::vector<vk::PresentModeKHR> const& availablePresentModes);
    static vk::Extent2D ChooseSwapExtent(vk::SurfaceCapabilitiesKHR const& capabilities);
    static uint32_t ChooseSwapMinImageCount(vk::SurfaceCapabilitiesKHR const& surfaceCapabilities);
    
    static Vulkan* GetInstance();

    RHIOutput* CreateRHIOutput();

private:
    vk::raii::Context Context;
    vk::raii::Instance Instance = nullptr;
    vk::raii::PhysicalDevice PhysicalDevice = nullptr;
    vk::raii::Device LogicalDevice = nullptr;
    vk::raii::Queue GraphicsQueue = nullptr;
    vk::raii::SurfaceKHR Surface = nullptr;
    vk::Extent2D SwapChainExtent = {};
    vk::SurfaceFormatKHR SwapChainSurfaceFormat = {};
    vk::raii::SwapchainKHR SwapChain = nullptr;
    std::vector<vk::Image> SwapChainImages;
    std::vector<vk::raii::ImageView> SwapChainImageViews;
    
    std::vector<const char *> requiredDeviceExtension = { vk::KHRSwapchainExtensionName };
};