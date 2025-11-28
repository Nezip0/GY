#include "main.h"
#include "manager.h"
#include "renderer.h"
#include "input.h"
#include "scene.h"
#include "game.h"
#include "title.h"
#include "timer.h"
#include "audio.h"
#include "mouse.h"
#include "mouseSwipeInput.h"

Scene* Manager::m_Scene = nullptr;
Scene* Manager::m_SceneNext = nullptr;

void Manager::Init()
{
	Timer::Instance().Init();

	Renderer::Init();
	Input::Init();
	Audio::InitMaster();

	m_Scene = new Title();
	m_Scene->Init();

}

void Manager::Uninit()
{
	m_Scene->Uninit();
	delete m_Scene;

	Audio::UninitMaster();
	Input::Uninit();
	Mouse_Finalize();
	Renderer::Uninit();

}

void Manager::Update()
{
	Timer::Instance().Tick();
	float dt = Timer::Instance().GetDeltaTime();

	Input::Update();
	MouseSwipeInput::Instance().Update();
	m_Scene->Update();
}

void Manager::Draw()
{
	Renderer::Begin();
	m_Scene->Draw();
	Renderer::End();

	if (m_SceneNext != nullptr)
	{
		m_Scene->Uninit();
		delete m_Scene;
		m_Scene = m_SceneNext;
		m_Scene->Init();
		m_SceneNext = nullptr;
	}
}