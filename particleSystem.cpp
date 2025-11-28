#include "particleSystem.h"
#include <cstdlib>
#include <algorithm>
#include "timer.h"


void ParticleSystem::Init()
{
	SetConfig(m_cfg);
}

void ParticleSystem::Uninit()
{
    if (m_quad) 
    {
        m_quad->Uninit();
        delete m_quad;
    }

    for (auto* mod : m_modules)
    {
        mod->Uninit();
        delete mod;
    }
    m_modules.clear();
}

Particle* ParticleSystem::GetNextAvailable()
{
    for (auto& p : m_pool)
    {
        if (!p.alive)
            return &p;
    }
    return nullptr;
}

XMFLOAT4 ParticleSystem::LerpColor(const XMFLOAT4& a, const XMFLOAT4& b, float t)
{
    return XMFLOAT4{
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t,
        a.w + (b.w - a.w) * t
    };
}

void ParticleSystem::ResetPool()
{
    m_pool.clear();
    m_pool.reserve(m_cfg.maxParticles);
    for (int i = 0; i < m_cfg.maxParticles; ++i)
    {
        Particle p{};
        p.alive = false;
        m_pool.push_back(p);
    }
    m_emitAccumulator = 0.0f;
}

void ParticleSystem::TriggerSpawnModules(Particle& p)
{
    for (auto* mod : m_modules)
    {
        mod->OnParticleSpawn(p, this);
    }
}

void ParticleSystem::Update()
{
    float dt = Timer::Instance().GetDeltaTime();

	if (m_targetGetter)
	{
        m_cfg.emitPosition = m_targetGetter();
	}

    Vector3 curEmitterPos;
    if (m_cfg.space == SimulationSpace::Local)
    {
        curEmitterPos = this->GetPosition() + m_cfg.emitPosition;
    }
    else
    {
        curEmitterPos = m_cfg.emitPosition;
    }

    Vector3 emitterDelta = curEmitterPos - m_prevEmitterPos;

    m_emitAccumulator += m_cfg.emitRate * dt;
    while (m_emitAccumulator >= 1.0f)
    {
        Particle* p = GetNextAvailable();
        if (!p) break;
        m_emitAccumulator -= 1.0f;

        p->alive = true;
        p->age = 0.0f;
        p->lifetime = m_cfg.particleLifetime;

        p->position = curEmitterPos;

        Vector3 v = m_cfg.baseVelocity;
        if (m_cfg.randomizeVelocity && m_cfg.velocityVariance > 0.0f)
        {
            float rx = ((float)rand() / RAND_MAX - 0.5f) * 2.0f * m_cfg.velocityVariance;
            float ry = ((float)rand() / RAND_MAX - 0.5f) * 2.0f * m_cfg.velocityVariance;
            float rz = ((float)rand() / RAND_MAX - 0.5f) * 2.0f * m_cfg.velocityVariance;
            v.x += rx;  v.y += ry;  v.z += rz;
        }
        p->velocity = v;
        p->acceleration = m_cfg.acceleration;
        p->startColor = m_cfg.startColor;
        p->endColor = m_cfg.endColor;
        p->startSize = m_cfg.startSize;
        p->endSize = m_cfg.endSize;

        TriggerSpawnModules(*p);
    }

    for (auto& p : m_pool)
    {
        if (!p.alive) continue;

        p.age += dt;
        if (p.age >= p.lifetime)
        {
            p.alive = false;

            if (p.trail)
            {
                p.trail->SetActive(false);
                p.trail = nullptr;
            }

            continue;
        }

        if (m_cfg.space == SimulationSpace::Local)
        {
            p.position += emitterDelta;
        }

        p.velocity += p.acceleration * dt;
        p.position += p.velocity * dt;

        for (auto* mod : m_modules)
        {
            mod->OnParticleUpdate(p, this, dt);
        }
    }

    m_prevEmitterPos = curEmitterPos;
}

void ParticleSystem::Draw()
{
    for (auto& p : m_pool)
    {
        if (!p.alive) continue;
        float t = p.age / p.lifetime;
        XMFLOAT4 col = LerpColor(p.startColor, p.endColor, t);
        float size = p.startSize + (p.endSize - p.startSize) * t;
        m_quad->SetPosition(p.position);
        m_quad->SetScale({ size, size, size });
		m_quad->SetColor(col);
        m_quad->Draw();
        for (auto* mod : m_modules)
        {
            mod->OnDraw(this);
        }
    }
}

void ParticleSystem::SetConfig(const PariticleConfig& cfg)
{
    m_cfg = cfg;
	ResetPool();

    if (!m_quad)
    {
        m_quad = new Billboard(m_cfg.texturePath, 1, 1);
        m_quad->Init();
    }
    else
    {
        m_quad->SetTexturePath(m_cfg.texturePath);
        m_quad->SetSize(1.0f, 1.0f);
    }
}
