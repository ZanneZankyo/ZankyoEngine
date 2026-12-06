#pragma once

#include "VulkanIncludes.h"
#include "../RHITexture.h"

class VulkanTexture final : public RHITexture
{
public:
    explicit VulkanTexture(const vk::Image& image, RHITextureDesc desc) noexcept
        : Image(image)
    {
        Desc = desc;
    }
    
    vk::Image& GetImage() { return Image; }
private:
    vk::Image Image;
};