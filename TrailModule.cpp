#include "TrailModule.h"
#include "particleSystem.h"

void TrailModule::OnParticleSpawn(Particle& p, ParticleSystem* system)
{
    if (p.trail) return;

    if (((float)rand() / RAND_MAX) > m_trailRatio)
        return;  

    Trail* t = new Trail();
    t->SetTargetPosition(p.position);
    t->Init();
	t->SetActive(true);
	t->SetWidth(m_width);
	t->SetColor(m_color);
    m_trails.push_back(t);

    p.trail = t;
}

void TrailModule::OnParticleUpdate(Particle& p, ParticleSystem* system, float dt)
{
    if (p.trail)
    {
        p.trail->SetTargetPosition(p.position);
		p.trail->Update();
    }
}

void TrailModule::OnParticleDeath(Particle& p, ParticleSystem* system)
{
    if (p.trail)
    {
        auto it = std::find(m_trails.begin(), m_trails.end(), p.trail);
        if (it != m_trails.end())
        {
            (*it)->Uninit();
            delete* it;
            m_trails.erase(it);
        }
        p.trail = nullptr;
    }
}

void TrailModule::OnDraw(ParticleSystem* system)
{
    for (Trail* t : m_trails)
    {
        if (t) t->Draw();
    }
}

void TrailModule::Uninit()
{
    for (Trail* t : m_trails)
    {
        if (t)
        {
            t->Uninit();
            delete t;
        }
    }
    m_trails.clear();
}
