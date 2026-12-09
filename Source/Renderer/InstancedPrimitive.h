#pragma once
#include "Primitive.h"

class InstancedPrimitive : public Primitive
{
public:
    uint32 AddInstance(const Vector3f& position, const Vector3f& direction = XAxis, const float uniformScale = 1.f);
    bool SetInstance(const uint32 instanceId, const Vector3f& position, const Vector3f& direction, const float uniformScale);
    bool SetInstancePosition(const uint32 instanceId, const Vector3f& position);
    bool SetInstanceDirection(const uint32 instanceId, const Vector3f& direction);
    bool SetInstanceScale(const uint32 instanceId, const float uniformScale);
    ShaderTypes::InstanceData& GetInstance(const uint32 instanceId) { return InstanceData[instanceId]; }
    void MarkDirty() { IsDirty = true; }
    
    virtual RHIBuffer* GetInstanceBuffer() override;
    int GetInstanceCount() const override { return static_cast<int>(InstanceData.size()); }
    void Reserve(int size) { InstanceData.reserve(size); };

private:
    bool IsDirty = true;
    UniquePtr<RHIBuffer> InstanceBuffer;
    std::vector<ShaderTypes::InstanceData> InstanceData;
};
