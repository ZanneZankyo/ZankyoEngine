#include "InstancedPrimitive.h"

#include "Math/Quaternion.h"

uint32 InstancedPrimitive::AddInstance(const Vector3f& position, const Vector3f& direction, const float uniformScale)
{
    ShaderTypes::InstanceData data = {position, uniformScale, Quaternion::FromDirection(direction)};
    InstanceData.push_back(data);
    IsDirty = true;
    return static_cast<uint32>(InstanceData.size() - 1);
}

bool InstancedPrimitive::SetInstance(const uint32 instanceId, const Vector3f& position, const Vector3f& direction, const float uniformScale)
{
    if (instanceId < InstanceData.size())
    {
        InstanceData[instanceId] = {position, uniformScale, Quaternion::FromDirection(direction)};
        IsDirty = true;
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
        IsDirty = true;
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
        IsDirty = true;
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
        IsDirty = true;
        return true;
    }
    else
    {
        return false;
    }
}

RHIBuffer* InstancedPrimitive::GetInstanceBuffer()
{
    if (IsDirty)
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
        IsDirty = false;
    }
    return InstanceBuffer.Get();
}
