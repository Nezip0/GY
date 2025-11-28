#pragma once
#include <vector>
#include "renderer.h"
#include "vector3.h"
#include "billboard.h"
#include "IParticleModule.h"
#include "trail.h"
enum class SimulationSpace 
{
	World,
	Local
};

struct Particle
{
    Vector3  position;
    Vector3  velocity;
    Vector3  acceleration;
    float    age;
    float    lifetime;
    XMFLOAT4    startColor;
    XMFLOAT4    endColor;
    float    startSize;
    float    endSize;
    bool     alive;

    Trail* trail = nullptr;
};

struct PariticleConfig
{
	SimulationSpace  space{ SimulationSpace ::World };
    Vector3       emitPosition{ 0, 1, 0 };
    Vector3       baseVelocity{ 0, 5, 0 };
    bool          randomizeVelocity{ true };
    float         velocityVariance{ 1.0f };
    Vector3       acceleration{ 0, -9.8f, 0 };
    float         emitRate{ 50.0f };
    float         particleLifetime{ 2.0f };
    XMFLOAT4         startColor{ 1, 1, 1, 1 };
    XMFLOAT4         endColor{ 1, 1, 1, 0 };
    float         startSize{ 0.2f };
    float         endSize{ 1.0f };
    int           maxParticles{ 100 };
    std::wstring  texturePath{ L"asset\\texture\\defaultParticle.png" };
};

class ParticleSystem : public GameObject
{
public:

	void Init() override;
	void Uninit() override;
    void Update() override;
    void Draw() override;

    void SetConfig(const PariticleConfig& cfg);

    void SetTargetGetter(std::function<Vector3()> getter) {m_targetGetter = getter;}

    void AddModule(IParticleModule* module)
    {
        m_modules.push_back(module);
    }

private:
    PariticleConfig         m_cfg;
    std::vector<Particle> m_pool;
    float                 m_emitAccumulator;
    Billboard* m_quad;
    Vector3 m_prevEmitterPos{ 0,0,0 };

    std::vector<IParticleModule*> m_modules;

    Particle* GetNextAvailable();
    XMFLOAT4 LerpColor(const XMFLOAT4& a, const XMFLOAT4& b, float t);
    std::function<Vector3()> m_targetGetter;

    void ResetPool();
    void TriggerSpawnModules(Particle& p);
};
