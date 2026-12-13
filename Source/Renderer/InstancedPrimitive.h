#pragma once
#include "Primitive.h"

class InstancedPrimitive : public Primitive
{
public:
    uint32 AddInstance(const Vector3f& position, const Vector3f& direction = XAxis, const float uniformScale = 1.f);
    uint32 AddInstance(const Vector3f& position, const Quaternion& quaternion, const float uniformScale = 1.f);
    bool SetInstance(const uint32 instanceId, const Vector3f& position, const Vector3f& direction, const float uniformScale);
    bool SetInstancePosition(const uint32 instanceId, const Vector3f& position);
    bool SetInstanceDirection(const uint32 instanceId, const Vector3f& direction);
    bool SetInstanceScale(const uint32 instanceId, const float uniformScale);
    ShaderTypes::InstanceData& GetInstance(const uint32 instanceId);
    
    void SetCustomData(const std::vector<uint8>& data) { CustomData = data; IsCustomDataDirty = true; }
    void SetCustomData(const void* data, uint32 byteSize);
    
    virtual RHIBuffer* GetInstanceBuffer() override;
    int GetInstanceCount() const override { return static_cast<int>(InstanceData.size()); }
    void Reserve(uint32 size) { InstanceData.reserve(size); }
    
    RHIBuffer* GetInstanceCustomDataBuffer();
    void ReserveCustomData(uint32 byteSize) { CustomData.reserve(byteSize); }
    
    void RemoveAndSwap(uint32 instanceId);
    void ClearInstances();

private:
    bool IsInstanceDataDirty = false;
    bool IsCustomDataDirty = false;
    
    UniquePtr<RHIBuffer> InstanceBuffer;
    std::vector<ShaderTypes::InstanceData> InstanceData;
    
    UniquePtr<RHIBuffer> CustomDataBuffer;
    std::vector<uint8> CustomData;
};
