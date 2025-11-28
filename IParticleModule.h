#pragma once
class ParticleSystem;
struct Particle;

class IParticleModule
{
public:
    virtual ~IParticleModule() = default;
    virtual void OnParticleSpawn(Particle& p, ParticleSystem* system) = 0;
    virtual void OnParticleUpdate(Particle& p, ParticleSystem* system, float dt) = 0;
	virtual void OnParticleDeath(Particle& p, ParticleSystem* system) = 0;
    virtual void OnDraw(ParticleSystem* system) = 0;
    virtual void Uninit() {}
};
