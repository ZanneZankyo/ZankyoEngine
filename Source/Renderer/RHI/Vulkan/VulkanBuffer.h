#pragma once

#include "VulkanIncludes.h"
#include "Vulkan.h"
#include "../RHIBuffer.h"

class VulkanBuffer : public RHIBuffer
{
public:
    VulkanBuffer(vk::raii::Buffer&& buffer, vk::raii::DeviceMemory&& memory, const RHIBufferDesc& desc)
        : Memory(std::move(memory)), Buffer(std::move(buffer))
    {
        Desc = desc;
        Buffer.bindMemory(*Memory, 0);
    }

    ~VulkanBuffer() override;

    vk::raii::Buffer& GetBuffer() { return Buffer; }
    vk::raii::DeviceMemory& GetMemory() { return Memory; }
    virtual void* MapData() override { return Memory.mapMemory(0, Desc.ByteSize); }
    virtual void UnmapData() override { Memory.unmapMemory(); }
private:
    friend class Vulkan;
    
    vk::raii::DeviceMemory Memory = nullptr;
    vk::raii::Buffer Buffer = nullptr;
};

inline VulkanBuffer::~VulkanBuffer()
{
    if (BindlessIndex != INDEX_NONE)
    {
        Vulkan::GetInstance()->RetireBindlessBuffer(BindlessIndex, std::move(Memory), std::move(Buffer));
    }
}
