#pragma once
#include <functional>

#include "InstancedPrimitive.h"
#include "Math/Color.h"
#include "Math/Vector.h"

struct Particle;
using ParticleCallback = std::function<void(Particle& particle)>;

// Emitter will handle particle life span
using ParticleUpdateCallback = std::function<void(Particle& particle, float deltaSeconds)>;

using ParticleRenderResourceCallback = std::function<void(InstancedPrimitive& particlePrimitives)>;

struct Particle
{
    Quaternion Orientation;
    Vector3f Position;
    float UniformScale = 1.f;
    Vector3f Velocity;
    float LifeSpan = 1.f;
    float Duration = 0.f;
    Color4b Color;
};

class ParticleEmitter
{
public:
    ParticleEmitter(const ParticleRenderResourceCallback& particlePrimitiveRenderResourceCallback, bool registerToSystem = true);
    ParticleEmitter(
        ParticleUpdateCallback&& particleUpdateCallback,
        const ParticleRenderResourceCallback& particlePrimitiveRenderResourceCallback, bool registerToSystem = true);
    ~ParticleEmitter();
    
    void Update(float deltaSeconds);
    void Burst(int newParticleCount, const ParticleCallback& particleCallback, const Particle& particleTemplate = {});
    void Render();
    
    void Reserve(uint32 size);
    
    uint32 GetParticleCount () const { return Particles.size(); }
protected:
    std::vector<Particle> Particles;
    std::vector<Color4b> ParticleColors;
    InstancedPrimitive Primitives;
    ParticleUpdateCallback UpdateCallback;
};

class ParticleSystem
{
public:
    static void Update(float deltaSeconds);
    static void Render();
    
    static void RegisterEmitter(ParticleEmitter* emitter);
    static void UnregisterEmitter(ParticleEmitter* emitter);
private:
    std::vector<ParticleEmitter *> Emitters;
};