#pragma once

#include "IParticleModule.h"
#include "trail.h"

class TrailModule : public IParticleModule
{
public:
    void OnParticleSpawn(Particle& p, ParticleSystem* system) override;
    void OnParticleUpdate(Particle& p, ParticleSystem* system, float dt) override;
	void OnParticleDeath(Particle& p, ParticleSystem* system) override;
    void OnDraw(ParticleSystem* system) override;
    void Uninit() override;

	void SetTrailRatio(float ratio) { m_trailRatio = ratio; }
	void SetColor(const XMFLOAT4& color) { m_color = color; }
	void SetWidth(float width) { m_width = width; }
	const std::vector<Trail*>& GetTrails() const { return m_trails; }

private:
    std::vector<Trail*> m_trails;
    float m_trailRatio = 0.5f;
	XMFLOAT4 m_color{ 1, 1, 1, 1 };
	float m_width = 0.1f; 
	bool m_active = true;


};
