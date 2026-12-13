#include "Particle.h"

#include "Engine/Array.h"

namespace
{
    ParticleSystem sSystem;
}

ParticleEmitter::ParticleEmitter(const ParticleRenderResourceCallback& particlePrimitiveRenderResourceCallback, bool registerToSystem)
{
    particlePrimitiveRenderResourceCallback(Primitives);
    if (registerToSystem)
    {
        ParticleSystem::RegisterEmitter(this);
    }
}

ParticleEmitter::ParticleEmitter(ParticleUpdateCallback&& particleUpdateCallback,
                                 const ParticleRenderResourceCallback& particlePrimitiveRenderResourceCallback,
                                 bool registerToSystem)
    : UpdateCallback(std::move(particleUpdateCallback))
{
    particlePrimitiveRenderResourceCallback(Primitives);
    if (registerToSystem)
    {
        ParticleSystem::RegisterEmitter(this);
    }
}

ParticleEmitter::~ParticleEmitter()
{
    ParticleSystem::UnregisterEmitter(this);
}

void ParticleEmitter::Update(float deltaSeconds)
{
    for (size_t i = Particles.size(); i > 0; --i)
    {
        size_t particleIndex = i - 1;
        Particle& particle = Particles[particleIndex];
        particle.Duration = std::clamp(particle.Duration + deltaSeconds, 0.f, particle.LifeSpan);
        UpdateCallback(particle, deltaSeconds);
        ParticleColors[particleIndex] = particle.Color;
        if (particle.Duration >= particle.LifeSpan)
        {
            ArrayUtils::RemoveAndSwap(Particles, particleIndex);
            ArrayUtils::RemoveAndSwap(ParticleColors, particleIndex);
            Primitives.RemoveAndSwap(static_cast<uint32>(particleIndex));
        }
        else
        {
            ShaderTypes::InstanceData& instanceData = Primitives.GetInstance(static_cast<uint32>(particleIndex));
            instanceData.WorldPosition = particle.Position;
            instanceData.Quaternion = particle.Orientation;
            instanceData.UniformScale = particle.UniformScale;
            ParticleColors[particleIndex] = particle.Color;
        }
    }
    
    Primitives.SetCustomData(ParticleColors.data(), ByteSize(ParticleColors));
}

void ParticleEmitter::Burst(int newParticleCount, const ParticleCallback& particleCallback, const Particle& particleTemplate)
{
    size_t prevSize = Particles.size();
    Particles.resize(prevSize + newParticleCount);
    ParticleColors.resize(prevSize + newParticleCount);
    for (size_t i = prevSize; i < Particles.size(); ++i)
    {
        Particle& particle = Particles[i];
        particle = particleTemplate;
        particleCallback(particle);
        ParticleColors[i] = particle.Color;
    }
    for (size_t i = prevSize; i < Particles.size(); ++i)
    {
        Particle& particle = Particles[i];
        Primitives.AddInstance(particle.Position, particle.Orientation, particle.UniformScale);
    }
}

void ParticleEmitter::Render()
{
    Renderer* renderer = Renderer::GetInstance();
    renderer->DrawPrimitiveInstanced(Primitives);
}

void ParticleEmitter::Reserve(uint32 size)
{
    Particles.reserve(size);
    ParticleColors.reserve(size);
    Primitives.Reserve(size);
}

void ParticleSystem::Update(float deltaSeconds)
{
    for (ParticleEmitter* emitter : sSystem.Emitters)
    {
        if (emitter)
        {
            emitter->Update(deltaSeconds);
        }
    }
}

void ParticleSystem::Render()
{
    for (ParticleEmitter* emitter : sSystem.Emitters)
    {
        if (emitter)
        {
            emitter->Render();
        }
    }
}

void ParticleSystem::RegisterEmitter(ParticleEmitter* emitter)
{
    if (std::ranges::find(sSystem.Emitters, emitter) == sSystem.Emitters.end())
    {
        sSystem.Emitters.push_back(emitter);
    }
}

void ParticleSystem::UnregisterEmitter(ParticleEmitter* emitter)
{
    auto found = std::ranges::find(sSystem.Emitters, emitter);
    if (found != sSystem.Emitters.end())
    {
        ArrayUtils::RemoveAndSwap(sSystem.Emitters, found);
    }
}
