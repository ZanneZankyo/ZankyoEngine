#pragma once

#include "VulkanIncludes.h"
#include "../RHITexture.h"

class VulkanTexture final : public RHITexture
{
public:
    VulkanTexture(vk::Image image, vk::raii::ImageView&& imageView, const RHITextureDesc& desc) noexcept
        : Image(image), ImageView(std::move(imageView))
    {
        Desc = desc;
    }

    VulkanTexture(vk::raii::DeviceMemory&& memory, vk::raii::Image&& image,
        vk::raii::ImageView&& imageView, const RHITextureDesc& desc) noexcept
        : Memory(std::move(memory)), OwnedImage(std::move(image)), Image(*OwnedImage), ImageView(std::move(imageView))
    {
        Desc = desc;
    }

    vk::Image GetImage() const { return Image; }
    vk::ImageView GetImageView() const { return *ImageView; }
private:
    vk::raii::DeviceMemory Memory = nullptr;
    vk::raii::Image OwnedImage = nullptr;
    vk::Image Image;
    vk::raii::ImageView ImageView;
};