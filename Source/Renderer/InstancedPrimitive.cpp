#include "InstancedPrimitive.h"

#include "Engine/Array.h"
#include "Math/Quaternion.h"

uint32 InstancedPrimitive::AddInstance(const Vector3f& position, const Vector3f& direction, const float uniformScale)
{
    InstanceData.emplace_back(position, uniformScale, Quaternion::FromDirection(direction));
    IsInstanceDataDirty = true;
    return static_cast<uint32>(InstanceData.size() - 1);
}

uint32 InstancedPrimitive::AddInstance(const Vector3f& position, const Quaternion& quaternion, const float uniformScale)
{
    InstanceData.emplace_back(position, uniformScale, quaternion);
    IsInstanceDataDirty = true;
    return static_cast<uint32>(InstanceData.size() - 1);
}

bool InstancedPrimitive::SetInstance(const uint32 instanceId, const Vector3f& position, const Vector3f& direction, const float uniformScale)
{
    if (instanceId < InstanceData.size())
    {
        InstanceData[instanceId] = {position, uniformScale, Quaternion::FromDirection(direction)};
        IsInstanceDataDirty = true;
        return true;
    }
    else
    {
        return false;
    }
}

bool InstancedPrimitive::SetInstancePosition(const uint32 instanceId, const Vector3f& position)
{
    if (instanceId < InstanceData.size())
    {
        InstanceData[instanceId].WorldPosition = position;
        IsInstanceDataDirty = true;
        return true;
    }
    else
    {
        return false;
    }
}

bool InstancedPrimitive::SetInstanceDirection(const uint32 instanceId, const Vector3f& direction)
{
    if (instanceId < InstanceData.size())
    {
        InstanceData[instanceId].Quaternion = Quaternion::FromDirection(direction);
        IsInstanceDataDirty = true;
        return true;
    }
    else
    {
        return false;
    }
}

bool InstancedPrimitive::SetInstanceScale(const uint32 instanceId, const float uniformScale)
{
    if (instanceId < InstanceData.size())
    {
        InstanceData[instanceId].UniformScale = uniformScale;
        IsInstanceDataDirty = true;
        return true;
    }
    else
    {
        return false;
    }
}

ShaderTypes::InstanceData& InstancedPrimitive::GetInstance(const uint32 instanceId)
{
    IsInstanceDataDirty = true;
    return InstanceData[instanceId];
}

void InstancedPrimitive::SetCustomData(const void* data, uint32 byteSize)
{
    if (CustomData.size() < byteSize)
    {
        CustomData.resize(byteSize, 0);
    }
    memcpy(CustomData.data(), data, byteSize);
    IsCustomDataDirty = true;
}

RHIBuffer* InstancedPrimitive::GetInstanceBuffer()
{
    if (IsInstanceDataDirty && !InstanceData.empty())
    {
        bool needsRecreate = false;
        if (!InstanceBuffer.IsValid())
        {
            needsRecreate = true;
        }
        else
        {
            const RHIBufferDesc& desc = InstanceBuffer->GetDesc();
            if (desc.ByteSize < ByteSize(InstanceData))
            {
                needsRecreate = true;
            }
        }
        
        uint32 byteSize = ByteSize(InstanceData);
        if (needsRecreate)
        {
            InstanceBuffer = RHIBuffer::Create({
                .ByteSize = byteSize,
                .Usage = RHIBufferUsageMask::StorageBuffer
            });
        }
        std::memcpy(InstanceBuffer->MapData(), InstanceData.data(), byteSize);
        InstanceBuffer->UnmapData();
        IsInstanceDataDirty = false;
    }
    return InstanceBuffer.Get();
}

RHIBuffer* InstancedPrimitive::GetInstanceCustomDataBuffer()
{
    if (IsCustomDataDirty && !CustomData.empty())
    {
        bool needsRecreate = false;
        if (!CustomDataBuffer.IsValid())
        {
            needsRecreate = true;
        }
        else
        {
            const RHIBufferDesc& desc = CustomDataBuffer->GetDesc();
            if (desc.ByteSize < ByteSize(CustomData))
            {
                needsRecreate = true;
            }
        }
        
        uint32 byteSize = ByteSize(CustomData);
        if (needsRecreate)
        {
            CustomDataBuffer = RHIBuffer::Create({
                .ByteSize = byteSize,
                .Usage = RHIBufferUsageMask::StorageBuffer
            });
        }
        std::memcpy(CustomDataBuffer->MapData(), CustomData.data(), byteSize);
        CustomDataBuffer->UnmapData();
        IsCustomDataDirty = false;
    }
    return CustomDataBuffer.Get();
}

void InstancedPrimitive::RemoveAndSwap(uint32 instanceId)
{
    ArrayUtils::RemoveAndSwap(InstanceData, instanceId);
}

void InstancedPrimitive::ClearInstances()
{
    InstanceData.clear();
    CustomData.clear();
    IsInstanceDataDirty = true;
}
