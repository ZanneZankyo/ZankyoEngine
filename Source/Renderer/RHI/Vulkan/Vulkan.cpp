#ifdef RHI_VULKAN

#include "EngineCore.h"
#include "Vulkan.h"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <limits>
#include <map>
#include <stdexcept>

#include "VulkanBuffer.h"
#include "VulkanCommandBuffer.h"
#include "VulkanGraphicsPipeline.h"
#include "VulkanShaderModule.h"
#include "VulkanSync.h"
#include "VulkanTypes.h"
#include "Engine/File.h"
#include "Platform/Application.h"
#include "Platform/Windows/WindowsApplication.h"

// refer from https://docs.vulkan.org/tutorial/latest/

Vulkan::Vulkan()
	: RHI()
{
	CreateRHIInstance();
	CreateSurface();
	PickPhysicalDevice();
	const auto formatFeatures = PhysicalDevice.getFormatProperties(ToVulkanType(SwapChainDepthStencilFormat)).optimalTilingFeatures;
	if (!(formatFeatures & vk::FormatFeatureFlagBits::eDepthStencilAttachment))
	{
		SwapChainDepthStencilFormat = RHIFormat::D32S8;
	}
	CreateLogicalDevice();
	CreateBindlessResources();
	ResizeSwapChains();
	CreateCommandPool();
	CreateCommandBuffers();
}

Vulkan::~Vulkan()
{
	LogicalDevice.getDispatcher()->vkDeviceWaitIdle(static_cast<VkDevice>(*LogicalDevice));
	for (auto& pair : GraphicsPipelines)
	{
		pair.second.Reset();
	}
	for (auto& pair : VertexShaderModules)
	{
		pair.second.Reset();
	}
	for (auto& pair : PixelShaderModules)
	{
		pair.second.Reset();
	}
	for (auto& pair : ComputeShaderModules)
	{
		pair.second.Reset();
	}
}

void Vulkan::CreateRHIInstance()
{
	const vk::ApplicationInfo appInfo{
		.pApplicationName   = ENGINE_NAME,
		.applicationVersion = VK_MAKE_VERSION(1, 0, 0),
		.pEngineName        = ENGINE_NAME,
		.engineVersion      = VK_MAKE_VERSION(1, 0, 0),
		.apiVersion         = vk::ApiVersion14
	};

	std::vector<char const*> requiredLayers;
#ifndef NDEBUG
	auto extensions = Context.enumerateInstanceExtensionProperties();
	std::cout << "available extensions:\n";
	for (const auto& extension : extensions) 
	{
		std::cout << '\t' << extension.extensionName << '\n';
	}
	requiredLayers.push_back("VK_LAYER_KHRONOS_validation");
#endif
	
	// Check if the required layers are supported by the Vulkan implementation.
	auto layerProperties = Context.enumerateInstanceLayerProperties();
	auto unsupportedLayerIt = std::ranges::find_if(
		requiredLayers,
	[&layerProperties](auto const &requiredLayer) 
		{
			return std::ranges::none_of(layerProperties,
			[requiredLayer](auto const &layerProperty)
			{
				return strcmp(layerProperty.layerName, requiredLayer) == 0;
			});
		}
	);
	if (unsupportedLayerIt != requiredLayers.end())
	{
		throw std::runtime_error("Required layer not supported: " + std::string(*unsupportedLayerIt));
	}

	std::vector<const char *> requiredExtensions = {vk::KHRSurfaceExtensionName};
	
#if PLATFORM_WINDOWS
	requiredExtensions.push_back(vk::KHRWin32SurfaceExtensionName);
#endif
	
	vk::InstanceCreateInfo createInfo{
		.pApplicationInfo        = &appInfo,
		.enabledLayerCount       = static_cast<uint32_t>(requiredLayers.size()),
		.ppEnabledLayerNames     = requiredLayers.data(),
		.enabledExtensionCount   = static_cast<uint32_t>(requiredExtensions.size()),
		.ppEnabledExtensionNames = requiredExtensions.data()
	};
	
	Instance = vk::raii::Instance(Context, createInfo);
}

void Vulkan::CreateSurface()
{
#if PLATFORM_WINDOWS
	if (WindowsApplication* windowsApplication = static_cast<WindowsApplication*>(Application::GetInstance()))
	{
		vk::Win32SurfaceCreateInfoKHR createInfo{
			.hinstance = GetModuleHandle(nullptr),
			.hwnd      = windowsApplication->GetHWND(),
		};
		Surface = Instance.createWin32SurfaceKHR(createInfo);
	}
	else
	{
		throw std::runtime_error("VulkanRHI::CreateSurface() - invalid window handle!");
	}
#endif
}

bool Vulkan::IsDeviceSuitable(vk::raii::PhysicalDevice const &physicalDevice) const
	{
		// Check if the physicalDevice supports the Vulkan 1.3 API version
		bool supportsVulkan1_3 = physicalDevice.getProperties().apiVersion >= vk::ApiVersion13;

		// Check if any of the queue families support graphics operations
		auto queueFamilies    = physicalDevice.getQueueFamilyProperties();
		bool supportsGraphics = std::ranges::any_of(queueFamilies, [](auto const &qfp) { return !!(qfp.queueFlags & vk::QueueFlagBits::eGraphics); });

		// Check if all required physicalDevice extensions are available
		auto availableDeviceExtensions = physicalDevice.enumerateDeviceExtensionProperties();
		bool supportsAllRequiredExtensions =
		    std::ranges::all_of(requiredDeviceExtension,
		                        [&availableDeviceExtensions](auto const &requiredDeviceExtension) {
			                        return std::ranges::any_of(availableDeviceExtensions,
			                                                   [requiredDeviceExtension](auto const &availableDeviceExtension) { return strcmp(availableDeviceExtension.extensionName, requiredDeviceExtension) == 0; });
		                        });

		// Check if the physicalDevice supports the required features
		auto features                 = physicalDevice.template getFeatures2<vk::PhysicalDeviceFeatures2,
		                                                                     vk::PhysicalDeviceVulkan11Features,
		                                                                     vk::PhysicalDeviceVulkan12Features,
		                                                                     vk::PhysicalDeviceVulkan13Features,
		                                                                     vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>();
		const auto& vulkan12Features = features.get<vk::PhysicalDeviceVulkan12Features>();
		const auto& vulkan13Features = features.get<vk::PhysicalDeviceVulkan13Features>();
		bool supportsRequiredFeatures = features.template get<vk::PhysicalDeviceVulkan11Features>().shaderDrawParameters &&
		                                vulkan12Features.descriptorIndexing &&
		                                vulkan12Features.shaderStorageBufferArrayNonUniformIndexing &&
		                                vulkan12Features.descriptorBindingStorageBufferUpdateAfterBind &&
		                                vulkan12Features.descriptorBindingUpdateUnusedWhilePending &&
		                                vulkan12Features.descriptorBindingPartiallyBound &&
		                                vulkan12Features.runtimeDescriptorArray &&
		                                vulkan13Features.synchronization2 &&
		                                vulkan13Features.dynamicRendering &&
		                                features.template get<vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>().extendedDynamicState;

		// Return true if the physicalDevice meets all the criteria
		return supportsVulkan1_3 && supportsGraphics && supportsAllRequiredExtensions && supportsRequiredFeatures;
	}

void Vulkan::PickPhysicalDevice()
{
	auto physicalDevices = vk::raii::PhysicalDevices(Instance);
	if (physicalDevices.empty())
	{
		throw std::runtime_error("failed to find GPUs with Vulkan support!");
	}

	// Use an ordered map to automatically sort candidates by increasing score
	std::multimap<int, vk::raii::PhysicalDevice> candidates;

	for (const auto& physicalDevice : physicalDevices)
	{
		if (IsDeviceSuitable(physicalDevice))
		{
			auto deviceProperties = physicalDevice.getProperties();
			auto deviceFeatures = physicalDevice.getFeatures();
			uint32_t deviceScore = 0;

			// Discrete GPUs have a significant performance advantage
			if (deviceProperties.deviceType == vk::PhysicalDeviceType::eDiscreteGpu) {
				deviceScore += 1000;
			}

			// Maximum possible size of textures affects graphics quality
			deviceScore += deviceProperties.limits.maxImageDimension2D;

			// Application can't function without geometry shaders
			/*if (!deviceFeatures.geometryShader)
			{
				continue;
			}*/
		
			if (deviceScore > 0)
			{
				candidates.insert(std::make_pair(deviceScore, physicalDevice));
			}
		}
	}

	// Check if the best candidate is suitable at all
	if (!candidates.empty() && candidates.rbegin()->first > 0)
	{
		PhysicalDevice = candidates.rbegin()->second;
	}
	else
	{
		throw std::runtime_error("failed to find a suitable GPU!");
	}
}

void Vulkan::CreateLogicalDevice()
{
	std::vector<vk::QueueFamilyProperties> queueFamilyProperties = PhysicalDevice.getQueueFamilyProperties();

	// get the first index into queueFamilyProperties which supports both graphics and present
	for (uint32_t qfpIndex = 0; qfpIndex < queueFamilyProperties.size(); qfpIndex++)
	{
		if ((queueFamilyProperties[qfpIndex].queueFlags & vk::QueueFlagBits::eGraphics) &&
		    PhysicalDevice.getSurfaceSupportKHR(qfpIndex, *Surface))
		{
			// found a queue family that supports both graphics and present
			QueueIndex = qfpIndex;
			break;
		}
	}
	if (QueueIndex == ~0)
	{
		throw std::runtime_error("Could not find a queue for graphics and present -> terminating");
	}

	const auto availableExtensions = PhysicalDevice.enumerateDeviceExtensionProperties();
	const auto hasExtension = [&availableExtensions](const char* name)
	{
		return std::ranges::any_of(availableExtensions, [name](const auto& extension)
		{
			return strcmp(extension.extensionName, name) == 0;
		});
	};
	const auto blendFeatures = PhysicalDevice.getFeatures2<vk::PhysicalDeviceFeatures2,
		vk::PhysicalDeviceExtendedDynamicState3FeaturesEXT, vk::PhysicalDeviceBlendOperationAdvancedFeaturesEXT>();
	const auto& dynamicBlend = blendFeatures.get<vk::PhysicalDeviceExtendedDynamicState3FeaturesEXT>();
	auto enabledExtensions = requiredDeviceExtension;
	DynamicBlendSupported = hasExtension(VK_EXT_EXTENDED_DYNAMIC_STATE_3_EXTENSION_NAME) &&
		dynamicBlend.extendedDynamicState3ColorBlendEnable && dynamicBlend.extendedDynamicState3ColorBlendEquation &&
		dynamicBlend.extendedDynamicState3ColorWriteMask;
	if (DynamicBlendSupported)
	{
		enabledExtensions.push_back(VK_EXT_EXTENDED_DYNAMIC_STATE_3_EXTENSION_NAME);
	}
	if (hasExtension(VK_EXT_BLEND_OPERATION_ADVANCED_EXTENSION_NAME) &&
	    blendFeatures.get<vk::PhysicalDeviceBlendOperationAdvancedFeaturesEXT>().advancedBlendCoherentOperations)
	{
		const auto properties = PhysicalDevice.getProperties2<vk::PhysicalDeviceProperties2,
			vk::PhysicalDeviceBlendOperationAdvancedPropertiesEXT>();
		const auto& advancedBlend = properties.get<vk::PhysicalDeviceBlendOperationAdvancedPropertiesEXT>();
		AdvancedBlendSupported = advancedBlend.advancedBlendMaxColorAttachments >= 1;
		AdvancedBlendMinusSupported = advancedBlend.advancedBlendAllOperations;
		if (AdvancedBlendSupported)
		{
			enabledExtensions.push_back(VK_EXT_BLEND_OPERATION_ADVANCED_EXTENSION_NAME);
		}
	}
	DynamicAdvancedBlendSupported = DynamicBlendSupported && AdvancedBlendSupported &&
		dynamicBlend.extendedDynamicState3ColorBlendAdvanced;

	// query for Vulkan 1.3 features
	vk::StructureChain<vk::PhysicalDeviceFeatures2,
	                   vk::PhysicalDeviceVulkan11Features,
	                   vk::PhysicalDeviceVulkan12Features,
	                   vk::PhysicalDeviceVulkan13Features,
	                   vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT,
	                   vk::PhysicalDeviceExtendedDynamicState3FeaturesEXT,
	                   vk::PhysicalDeviceBlendOperationAdvancedFeaturesEXT>
	    featureChain = {
	        {},                                    // vk::PhysicalDeviceFeatures2
	        {.shaderDrawParameters = true},        // vk::PhysicalDeviceVulkan11Features
	        {
	            .descriptorIndexing = true,
	            .shaderStorageBufferArrayNonUniformIndexing = true,
	            .descriptorBindingStorageBufferUpdateAfterBind = true,
	            .descriptorBindingUpdateUnusedWhilePending = true,
	            .descriptorBindingPartiallyBound = true,
	            .runtimeDescriptorArray = true
	        },
	        {.synchronization2 = true, .dynamicRendering = true}, // vk::PhysicalDeviceVulkan13Features
	        {.extendedDynamicState = true},        // vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT
	        {
	            .extendedDynamicState3ColorBlendEnable = DynamicBlendSupported,
	            .extendedDynamicState3ColorBlendEquation = DynamicBlendSupported,
	            .extendedDynamicState3ColorWriteMask = DynamicBlendSupported,
	            .extendedDynamicState3ColorBlendAdvanced = DynamicAdvancedBlendSupported
	        },
	        {.advancedBlendCoherentOperations = AdvancedBlendSupported}
	    };
	if (!DynamicBlendSupported)
	{
		featureChain.unlink<vk::PhysicalDeviceExtendedDynamicState3FeaturesEXT>();
	}
	if (!AdvancedBlendSupported)
	{
		featureChain.unlink<vk::PhysicalDeviceBlendOperationAdvancedFeaturesEXT>();
	}

	// create a Device
	float                     queuePriority = 0.5f;
	vk::DeviceQueueCreateInfo deviceQueueCreateInfo{
		.queueFamilyIndex = QueueIndex, 
		.queueCount = 1, 
		.pQueuePriorities = &queuePriority
	};
	vk::DeviceCreateInfo      deviceCreateInfo{
		.pNext                   = &featureChain.get<vk::PhysicalDeviceFeatures2>(),
		.queueCreateInfoCount    = 1,
		.pQueueCreateInfos       = &deviceQueueCreateInfo,
		.enabledExtensionCount   = static_cast<uint32_t>(enabledExtensions.size()),
		.ppEnabledExtensionNames = enabledExtensions.data()
	};
	
	LogicalDevice = vk::raii::Device(PhysicalDevice, deviceCreateInfo);
	
	GraphicsQueue = vk::raii::Queue(LogicalDevice, QueueIndex, 0);
}

void Vulkan::CreateBindlessResources()
{
	const auto properties = PhysicalDevice.getProperties2<vk::PhysicalDeviceProperties2,
	    vk::PhysicalDeviceVulkan12Properties>();
	const auto& limits = properties.get<vk::PhysicalDeviceVulkan12Properties>();
	const uint32 capacity = std::min({
	    1024u,
	    limits.maxPerStageDescriptorUpdateAfterBindStorageBuffers,
	    limits.maxDescriptorSetUpdateAfterBindStorageBuffers,
	    limits.maxPerStageUpdateAfterBindResources - 1, // Reserve one resource for frame constants.
	    limits.maxUpdateAfterBindDescriptorsInAllPools
	});
	if (capacity == 0)
	{
		throw std::runtime_error("The Vulkan device has no bindless storage buffer slots");
	}
	MaxBindlessBufferRange = properties.get<vk::PhysicalDeviceProperties2>().properties.limits.maxStorageBufferRange;

	const vk::DescriptorSetLayoutBinding binding{
		.binding = 0,
		.descriptorType = vk::DescriptorType::eStorageBuffer,
		.descriptorCount = capacity,
		.stageFlags = vk::ShaderStageFlagBits::eAllGraphics
	};
	const vk::DescriptorBindingFlags bindingFlags =
		vk::DescriptorBindingFlagBits::ePartiallyBound |
		vk::DescriptorBindingFlagBits::eUpdateAfterBind |
		vk::DescriptorBindingFlagBits::eUpdateUnusedWhilePending;
	const vk::DescriptorSetLayoutBindingFlagsCreateInfo flagsInfo{
		.bindingCount = 1,
		.pBindingFlags = &bindingFlags
	};
	BindlessSetLayout = vk::raii::DescriptorSetLayout(LogicalDevice, {
		.pNext = &flagsInfo,
		.flags = vk::DescriptorSetLayoutCreateFlagBits::eUpdateAfterBindPool,
		.bindingCount = 1,
		.pBindings = &binding
	});

	const vk::DescriptorPoolSize poolSize{
		.type = vk::DescriptorType::eStorageBuffer,
		.descriptorCount = capacity
	};
	BindlessPool = vk::raii::DescriptorPool(LogicalDevice, {
		.flags = vk::DescriptorPoolCreateFlagBits::eUpdateAfterBind |
		         vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet,
		.maxSets = 1,
		.poolSizeCount = 1,
		.pPoolSizes = &poolSize
	});
	const auto setLayout = *BindlessSetLayout;
	auto sets = LogicalDevice.allocateDescriptorSets({
		.descriptorPool = *BindlessPool,
		.descriptorSetCount = 1,
		.pSetLayouts = &setLayout
	});
	BindlessSet = std::move(sets.front());

	// ShaderGlobals.slangh declares gFrameConstants at set 1, binding 0.
	const vk::DescriptorSetLayoutBinding frameConstantsBinding{
		.binding = 0,
		.descriptorType = vk::DescriptorType::eUniformBufferDynamic,
		.descriptorCount = 1,
		.stageFlags = vk::ShaderStageFlagBits::eAllGraphics
	};
	FrameConstantsSetLayout = vk::raii::DescriptorSetLayout(LogicalDevice, {
		.bindingCount = 1,
		.pBindings = &frameConstantsBinding
	});
	const vk::DescriptorSetLayout setLayouts[] = {setLayout, *FrameConstantsSetLayout};
	const vk::PushConstantRange drawResources{
		.stageFlags = vk::ShaderStageFlagBits::eAllGraphics,
		.offset = 0,
		.size = sizeof(ShaderTypes::RHIDrawResources)
	};
	BindlessPipelineLayout = vk::raii::PipelineLayout(LogicalDevice, {
		.setLayoutCount = static_cast<uint32>(std::size(setLayouts)),
		.pSetLayouts = setLayouts,
		.pushConstantRangeCount = 1,
		.pPushConstantRanges = &drawResources
	});

	FreeBindlessBufferIndices.reserve(capacity);
	RetiredBindlessBuffers.reserve(capacity);
	for (uint32 index = capacity; index != 0; --index)
	{
		FreeBindlessBufferIndices.push_back(index - 1);
	}
}

bool Vulkan::CreateSwapChain()
{
	const auto surfaceCapabilities = PhysicalDevice.getSurfaceCapabilitiesKHR(*Surface);
	const auto extent = ChooseSwapExtent(surfaceCapabilities);
	if (extent.width == 0 || extent.height == 0)
	{
		return false;
	}

	const auto surfaceFormat = ChooseSwapSurfaceFormat(PhysicalDevice.getSurfaceFormatsKHR(*Surface));
	const auto presentMode = ChooseSwapPresentMode(PhysicalDevice.getSurfacePresentModesKHR(*Surface));
	vk::SwapchainCreateInfoKHR swapChainCreateInfo{
		.surface          = *Surface,
		.minImageCount    = ChooseSwapMinImageCount(surfaceCapabilities),
		.imageFormat      = surfaceFormat.format,
		.imageColorSpace  = surfaceFormat.colorSpace,
		.imageExtent      = extent,
		.imageArrayLayers = 1,
		.imageUsage       = vk::ImageUsageFlagBits::eColorAttachment,
		.imageSharingMode = vk::SharingMode::eExclusive,
		.preTransform     = surfaceCapabilities.currentTransform,
		.compositeAlpha   = vk::CompositeAlphaFlagBitsKHR::eOpaque,
		.presentMode      = presentMode,
		.clipped          = true,
		.oldSwapchain     = *SwapChain,
	};

	if (*SwapChain)
	{
		LogicalDevice.waitIdle();
	}

	try
	{
		vk::raii::SwapchainKHR newSwapChain(LogicalDevice, swapChainCreateInfo);
		const auto images = newSwapChain.getImages();
		std::vector<VulkanTexture> textures;
		std::vector<VulkanTexture> depthStencilTextures;
		std::vector<vk::raii::Semaphore> renderFinishedSemaphores;
		textures.reserve(images.size());
		depthStencilTextures.reserve(images.size());
		renderFinishedSemaphores.reserve(images.size());

		RHITextureDesc desc;
		desc.Dimension = {extent.width, extent.height};
		vk::ImageViewCreateInfo imageViewCreateInfo{
			.viewType = vk::ImageViewType::e2D,
			.format = surfaceFormat.format,
			.subresourceRange = {
				.aspectMask = vk::ImageAspectFlagBits::eColor,
				.levelCount = 1,
				.layerCount = 1
			}
		};
		for (const auto image : images)
		{
			imageViewCreateInfo.image = image;
			textures.emplace_back(image, vk::raii::ImageView(LogicalDevice, imageViewCreateInfo), desc);
			depthStencilTextures.emplace_back(CreateSwapChainDepthStencilTexture(extent));
			renderFinishedSemaphores.emplace_back(LogicalDevice, vk::SemaphoreCreateInfo{});
		}

		SwapChainImages = std::move(textures);
		SwapChainDepthStencilTextures = std::move(depthStencilTextures);
		SwapChain = std::move(newSwapChain);
		RenderFinishedSemaphores = std::move(renderFinishedSemaphores);
		SwapChainExtent = extent;
		SwapChainSurfaceFormat = surfaceFormat;
		return true;
	}
	catch (const std::exception& error)
	{
		// vkCreateSwapchainKHR retires oldSwapchain even if creation fails.
		CleanUpSwapChains();
		FramebufferResized = true;
		const std::string message = "Vulkan swapchain creation failed for " + std::to_string(extent.width) +
			"x" + std::to_string(extent.height) + ": " + error.what();
#if PLATFORM_WINDOWS
		OutputDebugStringA((message + "\n").c_str());
#endif
		throw std::runtime_error(message);
	}
}

VulkanTexture Vulkan::CreateSwapChainDepthStencilTexture(vk::Extent2D extent)
{
	const auto format = ToVulkanType(SwapChainDepthStencilFormat);
	vk::raii::DeviceMemory memory = nullptr;
	vk::raii::Image image(LogicalDevice, {
		.imageType = vk::ImageType::e2D,
		.format = format,
		.extent = {extent.width, extent.height, 1},
		.mipLevels = 1,
		.arrayLayers = 1,
		.samples = vk::SampleCountFlagBits::e1,
		.tiling = vk::ImageTiling::eOptimal,
		.usage = vk::ImageUsageFlagBits::eDepthStencilAttachment,
		.sharingMode = vk::SharingMode::eExclusive,
		.initialLayout = vk::ImageLayout::eUndefined
	});
	const auto requirements = image.getMemoryRequirements();
	memory = vk::raii::DeviceMemory(LogicalDevice, {
		.allocationSize = requirements.size,
		.memoryTypeIndex = FindMemoryType(requirements.memoryTypeBits, vk::MemoryPropertyFlagBits::eDeviceLocal)
	});
	image.bindMemory(*memory, 0);
	vk::raii::ImageView view(LogicalDevice, {
		.image = *image,
		.viewType = vk::ImageViewType::e2D,
		.format = format,
		.subresourceRange = {
			.aspectMask = GetVulkanImageAspects(SwapChainDepthStencilFormat),
			.levelCount = 1,
			.layerCount = 1
		}
	});
	return VulkanTexture(std::move(memory), std::move(image), std::move(view), {
		.Dimension = {extent.width, extent.height},
		.Format = SwapChainDepthStencilFormat
	});
}

RHIShaderModule* Vulkan::GetOrCreateShaderModule(const std::vector<int8>& spvByteCode, const RHIShaderType shaderType)
{
	vk::ShaderModuleCreateInfo createInfo{
		.codeSize = spvByteCode.size() * sizeof(char), 
		.pCode = reinterpret_cast<const uint32_t*>(spvByteCode.data())
	};
	switch (shaderType) {
	case RHIShaderType::Vertex:
		return new VulkanVertexShaderShaderModule(LogicalDevice, createInfo);
	case RHIShaderType::Pixel:
		return new VulkanPixelShaderShaderModule(LogicalDevice, createInfo);
	case RHIShaderType::Compute:
		return new VulkanComputeShaderShaderModule(LogicalDevice, createInfo);
	}
	throw std::invalid_argument("Vulkan::CreateShaderModule - invalid shader type");
}

std::optional<vk::BlendOp> Vulkan::GetAdvancedBlendOperation(const RHIBlendStates& states, bool dynamic) const
{
	const auto isAdvanced = [](RHIBlendOperation operation)
	{
		return operation == RHIBlendOperation::Multiply || operation == RHIBlendOperation::Minus;
	};
	if (!states.BlendStateEnabled || (!isAdvanced(states.ColorBlendOperation) && !isAdvanced(states.AlphaBlendOperation)))
	{
		return std::nullopt;
	}
	if (states.ColorBlendOperation != states.AlphaBlendOperation)
	{
		throw std::invalid_argument("Vulkan advanced blending requires the same color and alpha operations");
	}
	if (!(dynamic ? DynamicAdvancedBlendSupported : AdvancedBlendSupported) ||
	    (states.ColorBlendOperation == RHIBlendOperation::Minus && !AdvancedBlendMinusSupported))
	{
		throw std::runtime_error("The Vulkan device does not support the requested coherent advanced blend operation");
	}
	return ToVulkanType(states.ColorBlendOperation);
}

RHIGraphicsPipeline* Vulkan::GetOrCreateGraphicsPipeline(const RHIGraphicsPipelineDesc& desc)
{
	auto blendStates = desc.DynamicStates.BlendStates;
	blendStates.BlendStateEnabled = blendStates.BlendStateEnabled;
	const VulkanGraphicsPipeline::States states{
		.Blend = blendStates,
		.Depth = desc.DynamicStates.DepthStates,
		.Stencil = desc.DynamicStates.StencilState,
		.UseDynamicDepthStencilStates = desc.UseDynamicDepthStencilStates,
		.UseDynamicBlendStates = desc.UseDynamicBlendStates
	};
	const auto [first, last] = GraphicsPipelines.equal_range(desc.Name);
	for (auto it = first; it != last; ++it)
	{
		auto* pipeline = static_cast<VulkanGraphicsPipeline*>(it->second.Get());
		if (pipeline->GetStates() == states)
		{
			return pipeline;
		}
	}

	if (desc.UseDynamicBlendStates && !DynamicBlendSupported)
	{
		throw std::runtime_error("Dynamic blend states require Vulkan support for color blend enable, equation, and write mask");
	}
	GetAdvancedBlendOperation(blendStates, desc.UseDynamicBlendStates);

	std::vector<vk::DynamicState> dynamicStates = {
		vk::DynamicState::eViewport, 
		vk::DynamicState::eScissor
	};
	if (desc.UseDynamicDepthStencilStates)
	{
		const vk::DynamicState depthStencilDynamicStates[] = {
			vk::DynamicState::eDepthTestEnable,
			vk::DynamicState::eDepthWriteEnable,
			vk::DynamicState::eDepthCompareOp,
			vk::DynamicState::eStencilTestEnable,
			vk::DynamicState::eStencilOp,
			vk::DynamicState::eStencilCompareMask,
			vk::DynamicState::eStencilWriteMask,
			vk::DynamicState::eStencilReference
		};
		dynamicStates.insert(dynamicStates.end(), std::begin(depthStencilDynamicStates), std::end(depthStencilDynamicStates));
	}
	if (desc.UseDynamicBlendStates)
	{
		dynamicStates.insert(dynamicStates.end(), {
			vk::DynamicState::eColorBlendEnableEXT,
			vk::DynamicState::eColorBlendEquationEXT,
			vk::DynamicState::eColorWriteMaskEXT
		});
		if (DynamicAdvancedBlendSupported)
		{
			dynamicStates.push_back(vk::DynamicState::eColorBlendAdvancedEXT);
		}
	}

    vk::PipelineDynamicStateCreateInfo dynamicState{
	    .dynamicStateCount = static_cast<uint32_t>(dynamicStates.size()),
    	.pDynamicStates = dynamicStates.data()
    };
    
	const auto vertexInputBindingDesc = ToVulkanType(desc.VertexInputBindingDesc);
	const auto vertexInputAttributeDescs = ToVulkanType(desc.VertexInputAttributeDescs);
	
	vk::PipelineVertexInputStateCreateInfo vertexInputInfo{
		.vertexBindingDescriptionCount   = vertexInputAttributeDescs.empty() ? 0u : 1u,
		.pVertexBindingDescriptions      = vertexInputAttributeDescs.empty() ? nullptr : &vertexInputBindingDesc,
		.vertexAttributeDescriptionCount = static_cast<uint32_t>(vertexInputAttributeDescs.size()),
		.pVertexAttributeDescriptions    = vertexInputAttributeDescs.data()
	};
    
    vk::PipelineInputAssemblyStateCreateInfo inputAssembly{
	    .topology = ToVulkanType(desc.DynamicStates.PrimitiveTopology)
    };
    
    vk::Viewport viewport{
	    0.0f, 0.0f, 
    	static_cast<float>(SwapChainExtent.width), static_cast<float>(SwapChainExtent.height), 
        ShaderDefines::DepthNear, ShaderDefines::DepthFar
    };
    vk::Rect2D   scissor{
	    vk::Offset2D{0, 0}, 
    	SwapChainExtent
    };

    vk::PipelineViewportStateCreateInfo viewportState{
	    .viewportCount = 1, 
    	.pViewports = &viewport, 
    	.scissorCount = 1, 
    	.pScissors = &scissor
    };
    
    vk::PipelineRasterizationStateCreateInfo rasterizer{
    	.depthClampEnable        = vk::False,
    	.rasterizerDiscardEnable	= vk::False,
        .polygonMode             = ToVulkanType(desc.DynamicStates.PolygonMode),
        .cullMode                = ToVulkanType(desc.DynamicStates.CullMode),
        .frontFace               = ToVulkanType(desc.DynamicStates.FrontFace),
        .depthBiasEnable         = vk::False,
        .lineWidth = 1.0f
    };
    
    vk::PipelineMultisampleStateCreateInfo multisampling{
	    .rasterizationSamples = vk::SampleCountFlagBits::e1, 
    	.sampleShadingEnable = vk::False
    };
	const auto depthStencil = ToVulkanType(states.Depth, states.Stencil);
	const auto depthStencilFormat = ToVulkanType(SwapChainDepthStencilFormat);
    
    const auto colorBlendAttachment = ToVulkanType(blendStates);
    
    vk::PipelineColorBlendStateCreateInfo colorBlending{
        .logicOpEnable = vk::False, 
    	.logicOp = vk::LogicOp::eCopy, 
    	.attachmentCount = 1, 
    	.pAttachments = &colorBlendAttachment
    };
	
	VulkanVertexShaderShaderModule* vsModule = static_cast<VulkanVertexShaderShaderModule*>(desc.VertexShader);
	VulkanPixelShaderShaderModule* psModule = static_cast<VulkanPixelShaderShaderModule*>(desc.PixelShader);
	
	std::vector<vk::PipelineShaderStageCreateInfo> shaderStages;
	shaderStages.reserve(2);
	if (vsModule)
	{
		shaderStages.push_back(vsModule->GetShaderStageCreateInfo());
	}
	if (psModule)
	{
		shaderStages.push_back(psModule->GetShaderStageCreateInfo());
	}
	
	vk::StructureChain<vk::GraphicsPipelineCreateInfo, vk::PipelineRenderingCreateInfo> pipelineCreateInfoChain = {
		{
			.stageCount          = static_cast<uint32_t>(shaderStages.size()),
			.pStages             = shaderStages.data(),
			.pVertexInputState   = &vertexInputInfo,
			.pInputAssemblyState = &inputAssembly,
			.pViewportState      = &viewportState,
			.pRasterizationState = &rasterizer,
			.pMultisampleState   = &multisampling,
			.pDepthStencilState  = &depthStencil,
			.pColorBlendState    = &colorBlending,
			.pDynamicState       = &dynamicState,
			.layout              = *BindlessPipelineLayout,
			.renderPass          = nullptr
		},
		{
			.colorAttachmentCount = 1, 
			.pColorAttachmentFormats = &SwapChainSurfaceFormat.format,
			.depthAttachmentFormat = depthStencilFormat,
			.stencilAttachmentFormat = depthStencilFormat
		}
	};

	UniquePtr<RHIGraphicsPipeline> graphicsPipeline(new VulkanGraphicsPipeline(
		vk::raii::Pipeline(LogicalDevice, nullptr, pipelineCreateInfoChain.get<vk::GraphicsPipelineCreateInfo>()), states));
	return GraphicsPipelines.emplace(desc.Name, std::move(graphicsPipeline))->second.Get();
}

void Vulkan::CreateCommandPool()
{
	vk::CommandPoolCreateInfo poolInfo{
		.flags = vk::CommandPoolCreateFlagBits::eResetCommandBuffer,
		.queueFamilyIndex = QueueIndex
	};
	CommandPool = vk::raii::CommandPool(LogicalDevice, poolInfo);
}

void Vulkan::CreateCommandBuffers()
{
	const auto limits = PhysicalDevice.getProperties().limits;
	const auto alignment = limits.minUniformBufferOffsetAlignment;
	const auto frameConstantsStride = (sizeof(ShaderTypes::FrameConstants) + alignment - 1) / alignment * alignment;
	if (sizeof(ShaderTypes::FrameConstants) > limits.maxUniformBufferRange ||
	    frameConstantsStride > std::numeric_limits<uint32>::max())
	{
		throw std::runtime_error("FrameConstants exceeds the uniform buffer limits");
	}

	vk::CommandBufferAllocateInfo allocInfo{
		.commandPool = CommandPool, 
		.level = vk::CommandBufferLevel::ePrimary, 
		.commandBufferCount = MAX_FRAMES_IN_FLIGHT
	};
	vk::raii::CommandBuffers commandBuffers = vk::raii::CommandBuffers( LogicalDevice, allocInfo );
	CommandBuffers.reserve(commandBuffers.size());
	for (vk::raii::CommandBuffer& commandBuffer : commandBuffers)
	{
		CommandBuffers.emplace_back(new VulkanCommandBuffer(std::move(commandBuffer), static_cast<uint32>(frameConstantsStride)));
	}
}

RHISemaphore* Vulkan::CreateSemaphore()
{
	return new VulkanSemaphore(vk::raii::Semaphore(LogicalDevice, vk::SemaphoreCreateInfo()), LogicalDevice);
}

RHIFence* Vulkan::CreateFence()
{
	return new VulkanFence(vk::raii::Fence(LogicalDevice, {.flags = vk::FenceCreateFlagBits::eSignaled}), LogicalDevice);
}

RHIBuffer* Vulkan::CreateBuffer(const RHIBufferDesc& desc)
{
	const bool bindless = HasAnyFlags(desc.Usage, RHIBufferUsageMask::StorageBuffer);
	if (desc.ByteSize == 0 || (bindless && desc.ByteSize > MaxBindlessBufferRange))
	{
		throw std::invalid_argument("Invalid RHI buffer byte size");
	}

	vk::BufferCreateInfo bufferInfo{
		.size        = desc.ByteSize,
		.usage       = ToVulkanType(desc.Usage),
		.sharingMode = ToVulkanType(desc.SharingMode)
	};
	vk::raii::Buffer buffer = vk::raii::Buffer(LogicalDevice, bufferInfo);
	
	vk::MemoryRequirements memoryRequirements = buffer.getMemoryRequirements();
	vk::MemoryAllocateInfo memoryAllocateInfo{
		.allocationSize  = memoryRequirements.size,
		.memoryTypeIndex = FindMemoryType(memoryRequirements.memoryTypeBits, vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent)};
	vk::raii::DeviceMemory memory = vk::raii::DeviceMemory(LogicalDevice, memoryAllocateInfo);
	
	UniquePtr<VulkanBuffer> resource(new VulkanBuffer(std::move(buffer), std::move(memory), desc));
	if (bindless)
	{
		resource->BindlessIndex = RegisterBindlessBuffer(*resource->GetBuffer(), desc.ByteSize);
	}
	return resource.Release();
}

uint32 Vulkan::RegisterBindlessBuffer(vk::Buffer buffer, vk::DeviceSize size)
{
	if (FreeBindlessBufferIndices.empty())
	{
		throw std::runtime_error("The bindless storage buffer table is full");
	}

	const uint32 index = FreeBindlessBufferIndices.back();
	const vk::DescriptorBufferInfo bufferInfo{.buffer = buffer, .offset = 0, .range = size};
	const vk::WriteDescriptorSet write{
		.dstSet = *BindlessSet,
		.dstBinding = 0,
		.dstArrayElement = index,
		.descriptorCount = 1,
		.descriptorType = vk::DescriptorType::eStorageBuffer,
		.pBufferInfo = &bufferInfo
	};
	LogicalDevice.updateDescriptorSets(write, {});
	FreeBindlessBufferIndices.pop_back();
	return index;
}

void Vulkan::RetireBindlessBuffer(uint32 index, vk::raii::DeviceMemory&& memory, vk::raii::Buffer&& buffer) noexcept
{
	RetiredBindlessBuffers.push_back({index, std::move(memory), std::move(buffer)});
}

void Vulkan::ReleaseCompletedBuffers() noexcept
{
	const auto completed = RetiredBindlessBuffers.begin() + RetiredBufferCountAtSubmit;
	for (auto it = RetiredBindlessBuffers.begin(); it != completed; ++it)
	{
		it->Buffer = nullptr;
		it->Memory = nullptr;
		FreeBindlessBufferIndices.push_back(it->Index);
	}
	RetiredBindlessBuffers.erase(RetiredBindlessBuffers.begin(), completed);
	RetiredBufferCountAtSubmit = 0;
}

void Vulkan::Submit(RHICommandBuffer* commandBuffer, RHISemaphore* PresentCompleteSemaphore,
                    RHIFence* DrawFence, const uint32& SwapChainIndex)
{
	GraphicsQueue.waitIdle();
	ReleaseCompletedBuffers();
	VulkanCommandBuffer* vulkanCommandBuffer = static_cast<VulkanCommandBuffer*>(commandBuffer);
	VulkanSemaphore* vulkanPresentCompleteSemaphore = static_cast<VulkanSemaphore*>(PresentCompleteSemaphore);
	const auto& renderFinishedSemaphore = *RenderFinishedSemaphores[SwapChainIndex];
	VulkanFence* vulkanDrawFence = static_cast<VulkanFence*>(DrawFence);
	const auto waitDestinationStageMask = vk::PipelineStageFlagBits::eColorAttachmentOutput |
	    vk::PipelineStageFlagBits::eEarlyFragmentTests | vk::PipelineStageFlagBits::eLateFragmentTests;
	const vk::SubmitInfo   submitInfo{.waitSemaphoreCount   = 1,
									  .pWaitSemaphores      = &*vulkanPresentCompleteSemaphore->GetSemaphore(),
									  .pWaitDstStageMask    = &waitDestinationStageMask,
									  .commandBufferCount   = 1,
									  .pCommandBuffers      = &*vulkanCommandBuffer->GetCommandBuffer(),
									  .signalSemaphoreCount = 1,
									  .pSignalSemaphores    = &renderFinishedSemaphore};
	GraphicsQueue.submit(submitInfo, *vulkanDrawFence->GetFence());
	// Keep resources referenced by the current recording alive through this submit.
	RetiredBufferCountAtSubmit = RetiredBindlessBuffers.size();
	
	const vk::PresentInfoKHR presentInfoKHR{
		.waitSemaphoreCount = 1,
		.pWaitSemaphores    = &renderFinishedSemaphore,
		.swapchainCount     = 1,
		.pSwapchains        = &*SwapChain,
		.pImageIndices      = &SwapChainIndex};
	
	const auto result = GraphicsQueue.presentKHR(presentInfoKHR);
	if (result == vk::Result::eSuboptimalKHR || result == vk::Result::eErrorOutOfDateKHR)
	{
		FramebufferResized = true;
	}
}

void Vulkan::ResizeSwapChains()
{
	FramebufferResized = false;
	if (!CreateSwapChain())
	{
		FramebufferResized = true;
	}
}

void Vulkan::CleanUpSwapChains()
{
	SwapChainDepthStencilTextures.clear();
	SwapChainImages.clear();
	SwapChain = nullptr;
	RenderFinishedSemaphores.clear();
}

void Vulkan::CleanUp()
{
	CleanUpSwapChains();
}

uint32_t Vulkan::FindMemoryType(uint32_t typeFilter, vk::MemoryPropertyFlags properties)
{
	vk::PhysicalDeviceMemoryProperties memProperties = PhysicalDevice.getMemoryProperties();
	for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++)
	{
		if ((typeFilter & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags & properties) == properties)
		{
			return i;
		}
	}
	throw std::runtime_error("failed to find suitable memory type!");
}

vk::SurfaceFormatKHR Vulkan::ChooseSwapSurfaceFormat(std::vector<vk::SurfaceFormatKHR> const &availableFormats)
{
	assert(!availableFormats.empty());
	const auto formatIt = std::ranges::find_if(
		availableFormats,
		[](const auto &format)
		{
			return format.format == vk::Format::eB8G8R8A8Srgb && format.colorSpace == vk::ColorSpaceKHR::eSrgbNonlinear;
		});
	return formatIt != availableFormats.end() ? *formatIt : availableFormats[0];
}

vk::PresentModeKHR Vulkan::ChooseSwapPresentMode(std::vector<vk::PresentModeKHR> const &availablePresentModes)
{
	assert(std::ranges::any_of(availablePresentModes, [](auto presentMode) 
		{ return presentMode == vk::PresentModeKHR::eFifo; }));
	return std::ranges::any_of(availablePresentModes, [](const vk::PresentModeKHR value) 
		{ return vk::PresentModeKHR::eMailbox == value; }) ?
	   vk::PresentModeKHR::eMailbox :
	   vk::PresentModeKHR::eFifo;
}

vk::Extent2D Vulkan::ChooseSwapExtent(vk::SurfaceCapabilitiesKHR const &capabilities)
{
	int width, height;
	Application::GetInstance()->GetFramebufferSize(width, height);
	if (width <= 0 || height <= 0)
	{
		return {};
	}

	// currentExtent is only set to the special "undefined" value described above
	// when the window manager lets us choose the extent ourselves; any other value
	// means the surface already dictates a fixed extent that we must use as-is.
	if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max())
	{
		return capabilities.currentExtent;
	}
	
	return {
		std::clamp<uint32_t>(width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width),
		std::clamp<uint32_t>(height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height)
	};
}

uint32_t Vulkan::ChooseSwapMinImageCount(vk::SurfaceCapabilitiesKHR const &surfaceCapabilities)
{
	uint32_t minImageCount = std::max(3u, surfaceCapabilities.minImageCount);
	if ((0 < surfaceCapabilities.maxImageCount) && (surfaceCapabilities.maxImageCount < minImageCount))
	{
		minImageCount = surfaceCapabilities.maxImageCount;
	}
	return minImageCount;
}

Vulkan* Vulkan::GetInstance()
{
	return static_cast<Vulkan*>(RHI::GetInstance());
}

RHICommandBuffer* Vulkan::GetCommandBuffer(uint32 frameIndex)
{
	return CommandBuffers[frameIndex].Get();
}

std::optional<uint32> Vulkan::GetNextSwapChainTexture(RHISemaphore* semaphore)
{
	if (FramebufferResized)
	{
		ResizeSwapChains();
		if (FramebufferResized)
		{
			return std::nullopt;
		}
	}

	VulkanSemaphore* vulkanSemaphore = static_cast<VulkanSemaphore*>(semaphore);
	const auto [result, imageIndex] = SwapChain.acquireNextImage(UINT64_MAX, *vulkanSemaphore->GetSemaphore(), nullptr);
	switch (result)
	{
	case vk::Result::eSuccess:
		return imageIndex;
	case vk::Result::eSuboptimalKHR:
		FramebufferResized = true;
		return imageIndex;
	case vk::Result::eErrorOutOfDateKHR:
		FramebufferResized = true;
		return std::nullopt;
	default:
		throw std::runtime_error("vkAcquireNextImageKHR returned " + vk::to_string(result));
	}
}

#endif
