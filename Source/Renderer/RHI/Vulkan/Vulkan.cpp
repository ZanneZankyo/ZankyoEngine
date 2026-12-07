#ifdef RHI_VULKAN

#include "EngineCore.h"
#include "Vulkan.h"

#include <iostream>
#include <map>
#include <stdexcept>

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
	CreateLogicalDevice();
	CreateSwapChain();
	CreateImageViews();
	CreateCommandPool();
	CreateCommandBuffer();
}

Vulkan::~Vulkan()
{}

void Vulkan::CreateRHIInstance()
{
	const vk::ApplicationInfo appInfo{
		.pApplicationName   = ENGINE_NAME,
		.applicationVersion = VK_MAKE_VERSION(1, 0, 0),
		.pEngineName        = ENGINE_NAME,
		.engineVersion      = VK_MAKE_VERSION(1, 0, 0),
		.apiVersion         = vk::ApiVersion14
	};

#ifdef NDEBUG
	constexpr bool enableValidationLayers = false;
#else
	constexpr bool enableValidationLayers = true;
	
	auto extensions = Context.enumerateInstanceExtensionProperties();
	std::cout << "available extensions:\n";
	for (const auto& extension : extensions) 
	{
		std::cout << '\t' << extension.extensionName << '\n';
	}
	
	const std::vector<char const*> validationLayers = 
	{
		"VK_LAYER_KHRONOS_validation"
	};
#endif
	
	std::vector<char const*> requiredLayers;
	if (enableValidationLayers)
	{
		requiredLayers.assign(validationLayers.begin(), validationLayers.end());
	}
	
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
		                                                                     vk::PhysicalDeviceVulkan13Features,
		                                                                     vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>();
		const auto& vulkan13Features = features.get<vk::PhysicalDeviceVulkan13Features>();
		bool supportsRequiredFeatures = features.template get<vk::PhysicalDeviceVulkan11Features>().shaderDrawParameters &&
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

	// query for Vulkan 1.3 features
	vk::StructureChain<vk::PhysicalDeviceFeatures2,
	                   vk::PhysicalDeviceVulkan11Features,
	                   vk::PhysicalDeviceVulkan13Features,
	                   vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>
	    featureChain = {
	        {},                                    // vk::PhysicalDeviceFeatures2
	        {.shaderDrawParameters = true},        // vk::PhysicalDeviceVulkan11Features
	        {.synchronization2 = true, .dynamicRendering = true}, // vk::PhysicalDeviceVulkan13Features
	        {.extendedDynamicState = true}         // vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT
	    };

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
		.enabledExtensionCount   = static_cast<uint32_t>(requiredDeviceExtension.size()),
		.ppEnabledExtensionNames = requiredDeviceExtension.data()
	};
	
	LogicalDevice = vk::raii::Device(PhysicalDevice, deviceCreateInfo);
	
	GraphicsQueue = vk::raii::Queue(LogicalDevice, QueueIndex, 0);
}

void Vulkan::CreateSwapChain()
{
	vk::SurfaceCapabilitiesKHR surfaceCapabilities = PhysicalDevice.getSurfaceCapabilitiesKHR(*Surface);
	SwapChainExtent                                = ChooseSwapExtent(surfaceCapabilities);
	uint32_t minImageCount                         = ChooseSwapMinImageCount(surfaceCapabilities);

	std::vector<vk::SurfaceFormatKHR> availableFormats = PhysicalDevice.getSurfaceFormatsKHR(*Surface);
	SwapChainSurfaceFormat                             = ChooseSwapSurfaceFormat(availableFormats);
	
	std::vector<vk::PresentModeKHR> availablePresentModes = PhysicalDevice.getSurfacePresentModesKHR(*Surface);
	vk::SwapchainCreateInfoKHR swapChainCreateInfo{
		.surface          = *Surface,
		.minImageCount    = minImageCount,
		.imageFormat      = SwapChainSurfaceFormat.format,
		.imageColorSpace  = SwapChainSurfaceFormat.colorSpace,
		.imageExtent      = SwapChainExtent,
		.imageArrayLayers = 1,
		.imageUsage       = vk::ImageUsageFlagBits::eColorAttachment,
		.imageSharingMode = vk::SharingMode::eExclusive,
		.preTransform     = surfaceCapabilities.currentTransform,
		.compositeAlpha   = vk::CompositeAlphaFlagBitsKHR::eOpaque,
		.presentMode      = ChooseSwapPresentMode(availablePresentModes),
		.clipped          = true,
		.oldSwapchain     = nullptr, // TODO: resizing
	};
	
	RHITextureDesc desc;
	desc.Dimension = {SwapChainExtent.width, SwapChainExtent.height};
	
	SwapChain = vk::raii::SwapchainKHR(LogicalDevice, swapChainCreateInfo);
	std::vector<vk::Image> swapChainImages = SwapChain.getImages();
	SwapChainImages.reserve(swapChainImages.size());
	for (vk::Image& vkImages : swapChainImages)
	{
		SwapChainImages.emplace_back(vkImages, desc);
	}
}

void Vulkan::CreateImageViews()
{
	assert(SwapChainImageViews.empty());

	vk::ImageViewCreateInfo imageViewCreateInfo{ 
		.viewType         = vk::ImageViewType::e2D,
		.format           = SwapChainSurfaceFormat.format,
		.subresourceRange = {vk::ImageAspectFlagBits::eColor, 0, 1, 0, 1} 
	};
	imageViewCreateInfo.components = {
		vk::ComponentSwizzle::eIdentity, 
		vk::ComponentSwizzle::eIdentity, 
		vk::ComponentSwizzle::eIdentity, 
		vk::ComponentSwizzle::eIdentity
	};
	imageViewCreateInfo.subresourceRange = {
		.aspectMask = vk::ImageAspectFlagBits::eColor, 
		.levelCount = 1u, 
		.layerCount = 1u
	};
	for (auto &image : SwapChainImages)
	{
		imageViewCreateInfo.image = image.GetImage();
		SwapChainImageViews.emplace_back( LogicalDevice, imageViewCreateInfo );
	}
}

RHIShaderModule* Vulkan::CreateShaderModule(const std::vector<int8>& spvByteCode, const RHIShaderType shaderType)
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

RHIGraphicsPipeline* Vulkan::CreateGraphicsPipeline(const RHIGraphicsPipelineDesc& desc)
{
	auto found = GraphicsPipelines.find(desc.Name);
	if (found != GraphicsPipelines.end())
	{
		return found->second;
	}
	
	std::vector<vk::DynamicState> dynamicStates = {
		vk::DynamicState::eViewport, 
		vk::DynamicState::eScissor
	};

    vk::PipelineDynamicStateCreateInfo dynamicState{
	    .dynamicStateCount = static_cast<uint32_t>(dynamicStates.size()),
    	.pDynamicStates = dynamicStates.data()
    };
    
    vk::PipelineVertexInputStateCreateInfo vertexInputInfo;
    
    vk::PipelineInputAssemblyStateCreateInfo inputAssembly{
	    .topology = ToVulkanType(desc.DynamicStates.PrimitiveTopology)
    };
    
    vk::Viewport viewport{
	    0.0f, 0.0f, 
    	static_cast<float>(SwapChainExtent.width), static_cast<float>(SwapChainExtent.height), 
    	0.0f, 1.0f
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
    
    vk::PipelineColorBlendAttachmentState colorBlendAttachment{
        .blendEnable    = ToVulkanType(desc.DynamicStates.EnableBlend),
        .colorWriteMask = ToVulkanType(desc.DynamicStates.ColorWriteMask)
    };
    
    vk::PipelineColorBlendStateCreateInfo colorBlending{
        .logicOpEnable = vk::False, 
    	.logicOp = vk::LogicOp::eCopy, 
    	.attachmentCount = 1, 
    	.pAttachments = &colorBlendAttachment
    };
	
    vk::PipelineLayoutCreateInfo pipelineLayoutInfo{
        .setLayoutCount = 0, 
        .pushConstantRangeCount = 0
    };
    vk::raii::PipelineLayout pipelineLayout = vk::raii::PipelineLayout(LogicalDevice, pipelineLayoutInfo);
	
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
			.pColorBlendState    = &colorBlending,
			.pDynamicState       = &dynamicState,
			.layout              = pipelineLayout,
			.renderPass          = nullptr
		},
		{
			.colorAttachmentCount = 1, 
			.pColorAttachmentFormats = &SwapChainSurfaceFormat.format
		}
	};
	
	//vk::raii::Pipeline graphicsPipeline = vk::raii::Pipeline(LogicalDevice, nullptr, pipelineCreateInfoChain.get<vk::GraphicsPipelineCreateInfo>());
	VulkanGraphicsPipeline* graphicsPipeline = new VulkanGraphicsPipeline(vk::raii::Pipeline(LogicalDevice, nullptr, pipelineCreateInfoChain.get<vk::GraphicsPipelineCreateInfo>()));
	
	GraphicsPipelines[desc.Name] = graphicsPipeline;
	
	return graphicsPipeline;
}

void Vulkan::CreateCommandPool()
{
	vk::CommandPoolCreateInfo poolInfo{
		.flags = vk::CommandPoolCreateFlagBits::eResetCommandBuffer,
		.queueFamilyIndex = QueueIndex
	};
	CommandPool = vk::raii::CommandPool(LogicalDevice, poolInfo);
}

void Vulkan::CreateCommandBuffer()
{
	vk::CommandBufferAllocateInfo allocInfo{
		.commandPool = CommandPool, 
		.level = vk::CommandBufferLevel::ePrimary, 
		.commandBufferCount = 1u
	};

	CommandBuffer = new VulkanCommandBuffer(std::move(vk::raii::CommandBuffers(LogicalDevice, allocInfo).front()));
}

RHISemaphore* Vulkan::CreateSemaphore()
{
	return new VulkanSemaphore(vk::raii::Semaphore(LogicalDevice, vk::SemaphoreCreateInfo()), LogicalDevice);
}

RHIFence* Vulkan::CreateFence()
{
	return new VulkanFence(vk::raii::Fence(LogicalDevice, {.flags = vk::FenceCreateFlagBits::eSignaled}), LogicalDevice);
}

void Vulkan::Submit(RHICommandBuffer* commandBuffer)
{
	/*GraphicsQueue.waitIdle();
	VulkanCommandBuffer* vulkanCommandBuffer = static_cast<VulkanCommandBuffer*>(commandBuffer);
	vk::PipelineStageFlags waitDestinationStageMask( vk::PipelineStageFlagBits::eColorAttachmentOutput );
	const vk::SubmitInfo   submitInfo{.waitSemaphoreCount   = 1,
									  .pWaitSemaphores      = &*presentCompleteSemaphore,
									  .pWaitDstStageMask    = &waitDestinationStageMask,
									  .commandBufferCount   = 1,
									  .pCommandBuffers      = &*commandBuffer,
									  .signalSemaphoreCount = 1,
									  .pSignalSemaphores    = &*renderFinishedSemaphore};
	GraphicsQueue.submit(*(vulkanCommandBuffer->GetCommandBuffer()));*/
}

void Vulkan::Submit(RHICommandBuffer* commandBuffer, RHISemaphore* PresentCompleteSemaphore,
	RHISemaphore* RenderFinishedSemaphore, RHIFence* DrawFence, const uint32& SwapChainIndex)
{
	GraphicsQueue.waitIdle();
	VulkanCommandBuffer* vulkanCommandBuffer = static_cast<VulkanCommandBuffer*>(commandBuffer);
	VulkanSemaphore* vulkanPresentCompleteSemaphore = static_cast<VulkanSemaphore*>(PresentCompleteSemaphore);
	VulkanSemaphore* vulkanRenderFinishedSemaphore = static_cast<VulkanSemaphore*>(RenderFinishedSemaphore);
	VulkanFence* vulkanDrawFence = static_cast<VulkanFence*>(DrawFence);
	vk::PipelineStageFlags waitDestinationStageMask( vk::PipelineStageFlagBits::eColorAttachmentOutput );
	const vk::SubmitInfo   submitInfo{.waitSemaphoreCount   = 1,
									  .pWaitSemaphores      = &*vulkanPresentCompleteSemaphore->GetSemaphore(),
									  .pWaitDstStageMask    = &waitDestinationStageMask,
									  .commandBufferCount   = 1,
									  .pCommandBuffers      = &*vulkanCommandBuffer->GetCommandBuffer(),
									  .signalSemaphoreCount = 1,
									  .pSignalSemaphores    = &*vulkanRenderFinishedSemaphore->GetSemaphore()};
	GraphicsQueue.submit(submitInfo, *vulkanDrawFence->GetFence());
	
	const vk::PresentInfoKHR presentInfoKHR{
		.waitSemaphoreCount = 1,
		.pWaitSemaphores    = &*vulkanRenderFinishedSemaphore->GetSemaphore(),
		.swapchainCount     = 1,
		.pSwapchains        = &*SwapChain,
		.pImageIndices      = &SwapChainIndex};
	
	auto result = GraphicsQueue.presentKHR(presentInfoKHR);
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
	// currentExtent is only set to the special "undefined" value described above
	// when the window manager lets us choose the extent ourselves; any other value
	// means the surface already dictates a fixed extent that we must use as-is.
	if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max())
	{
		return capabilities.currentExtent;
	}
	
	int width, height;
	Application::GetInstance()->GetFramebufferSize(width, height);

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

RHICommandBuffer* Vulkan::GetCommandBuffer()
{
	return CommandBuffer;
}

uint32 Vulkan::GetNextSwapChainTexture(RHISemaphore* semaphore)
{
	VulkanSemaphore* vulkanSemaphore = static_cast<VulkanSemaphore*>(semaphore);
	auto [result, imageIndex] = SwapChain.acquireNextImage(UINT64_MAX, *vulkanSemaphore->GetSemaphore(), nullptr);
	if (result == vk::Result::eSuccess || result == vk::Result::eSuboptimalKHR)
	{
		return imageIndex;
	}
	else
	{
		throw std::runtime_error("Vulkan::GetNextSwapChainTexture - failed to get next swap chain index");
	}
}

RHIOutput* Vulkan::CreateRHIOutput()
{
	return nullptr;
}

#endif
