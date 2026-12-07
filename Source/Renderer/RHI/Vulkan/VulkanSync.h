#pragma once

#include "VulkanIncludes.h"
#include "../RHISync.h"

class VulkanSemaphore : public RHISemaphore
{
public:
    explicit VulkanSemaphore(vk::raii::Semaphore&& semaphore, vk::raii::Device& device)
        : Semaphore(std::move(semaphore)), Device(device)
    {}
    
    vk::raii::Semaphore& GetSemaphore() { return Semaphore; }
private:
    vk::raii::Semaphore Semaphore;
    vk::raii::Device& Device;
};

class VulkanFence final : public RHIFence
{
public:
    explicit VulkanFence(vk::raii::Fence&& fence, vk::raii::Device& device)
        : Fence(std::move(fence)), Device(device)
    {}

    bool Wait() override { return Device.waitForFences(*Fence, vk::True, UINT64_MAX) == vk::Result::eSuccess; }
    void Reset() override { Device.resetFences(*Fence); }
    vk::raii::Fence& GetFence() { return Fence; }
private:
    vk::raii::Fence Fence;
    vk::raii::Device& Device;
};