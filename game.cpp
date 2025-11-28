#include "main.h"
#include "manager.h"
#include "renderer.h"
#include "game.h"
#include "camera.h"
#include "field.h"
#include "enemy.h"
#include "player.h"
#include "polygon2D.h"
#include "input.h"
#include "title.h"
#include "particleSystem.h"
#include "result.h"
#include "trail.h"
#include "trailModule.h"
#include "sky.h"
#include "score.h"
#include "meshField.h"
#include <random>

void Game::Init()
{
	auto camera = AddGameObject<Camera>({ 0, 5, -10 }, RenderQueue::Opaque);
	//auto field = AddGameObject<Field>({ 0, 0, 0 }, RenderQueue::Opaque);
	auto field = AddGameObject<MeshField>({ 0, 0, 0 }, RenderQueue::Opaque);
	auto player = AddGameObject<Player>({ 0, 0, 0 }, RenderQueue::Opaque);
	auto sky = AddGameObject<Sky>({ 0, 0, 0 }, RenderQueue::Opaque);

	player->SetScale({0.01f,0.01f,0.01f});

	// ==================================
	std::mt19937 rng(std::random_device{}());
	std::uniform_real_distribution<float> dist(-22.0f, 22.0f);

	const int enemyCount = 15;
	for (int i = 0; i < enemyCount; ++i)
	{
		float x = dist(rng);
		float z = dist(rng);
		auto enemy = AddGameObject<Enemy>({ x, 0, z }, RenderQueue::Opaque);
		enemy->SetScale({ 1.4f, 1.4f, 1.4 });
	}

	PariticleConfig cfg;
	cfg.space			  = SimulationSpace::World;
	cfg.emitPosition      = Vector3(0,0,0);
	cfg.baseVelocity      = player->GetVelocity();
	cfg.randomizeVelocity = true;
	cfg.velocityVariance  = 3.0f;
	cfg.acceleration      = Vector3(0,-9.8f,0);
	cfg.emitRate          = 60.0f;
	cfg.particleLifetime  = 1.2f;
	cfg.startColor        = {1,1,1,1};
	cfg.endColor          = {0.7,0.8,1,0.5};
	cfg.startSize         = 0.18f;
	cfg.endSize           = 0.8f;
	cfg.maxParticles      = 100;
	cfg.texturePath		  = L"asset\\texture\\defaultParticle.png";
	    
	auto ps = Manager::GetScene()->AddGameObject<ParticleSystem>({ 0, 0, 0 }, RenderQueue::Transparent);
	ps->SetConfig(cfg);
	ps->SetTargetGetter([player]()
		{
		return player->GetPosition() + player->GetDirection(Direction::Forward)*-1.0f + Vector3(0.0f, 0.55f,0.0f);
		});

	auto trailModule = new TrailModule();
	trailModule->SetTrailRatio(0.4f);
	trailModule->SetWidth(0.5f);
	trailModule->SetColor({ 1, 1, 1, 0.1f });
	ps->AddModule(trailModule);

	auto score = Manager::GetScene()->AddGameObject<Score>();
	score->SetPosition({ 100.0f, 50.0f, 0.0f });
	score->SetScale({ 20.0f, 40.0f, 1.0f });
	score->SetColor({ 1.0f, 1.0f, 1.0f, 1.0f });

	//auto bgm = Manager::GetScene()->AddAudio("asset\\audio\\UniverseBgm.wav");
	auto amb = Manager::GetScene()->AddAudio("asset\\audio\\UniverseAmbient.wav");
	//bgm->Play(true);
	amb->Play(true);
}

void Game::Update()
{
	Scene::Update();

	if (auto score = Manager::GetScene()->GetGameObject<Score>())
	{
		if (score->GetScore() >= 100) {
			Manager::SetScene<Result>();
			return;
		}
	}
}

void Game::Uninit()
{
}
