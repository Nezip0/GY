#include "main.h"
#include "manager.h"
#include "renderer.h"
#include "scene.h"
#include "camera.h"
#include <algorithm>
#include <vector>

void Scene::Init()
{}

void Scene::Uninit()
{
	for (auto GameObject : g_GameObjects)
	{
		GameObject->Uninit();
		delete GameObject;
	}
	for (auto audio : g_AudioClips)
	{
		audio->Uninit();
		delete audio;
	}
	g_GameObjects.clear();
	g_AudioClips.clear();
}

void Scene::Update()
{
	for (auto GameObject : g_GameObjects)
	{
		GameObject->Update();
	}

	g_GameObjects.remove_if([](GameObject* obj)
		{
			return obj->Destroy();
		});
}

void Scene::Draw()
{
	std::vector<GameObject*> opaqueQueue;
	std::vector<GameObject*> transparentQueue;
	std::vector<GameObject*> overlayQueue;

	Camera* camera = GetGameObject<Camera>();
	Vector3 cameraPos = camera ? camera->GetPosition() : Vector3(0, 0, 0);

	// 分类
	for (auto obj : g_GameObjects)
	{
		switch (obj->GetRenderQueue())
		{
		case RenderQueue::Opaque:
			opaqueQueue.push_back(obj);
			break;
		case RenderQueue::Transparent:
			transparentQueue.push_back(obj);
			break;
		case RenderQueue::Overlay:
			overlayQueue.push_back(obj);
			break;
		}
	}

	// 1️⃣ 渲染不透明物体
	for (auto obj : opaqueQueue)
	{
		// 设置不透明状态（如关闭 alpha blend，开启 ZWrite）
		Renderer::SetRenderStateOpaque();
		obj->Draw();
	}

	// 2️⃣ 排序 + 渲染透明物体
	std::sort(transparentQueue.begin(), transparentQueue.end(), [&](GameObject* a, GameObject* b) {
		return (a->GetPosition() - cameraPos).lengthSquared() > (b->GetPosition() - cameraPos).lengthSquared();
		});

	for (auto obj : transparentQueue)
	{
		// 设置透明状态（如开启 alpha blend，关闭 ZWrite）
		Renderer::SetRenderStateTransparent();
		obj->Draw();
	}

	Renderer::SetDepthEnable(false);
	Renderer::SetWorldViewProjection2D();
	// UI 通常也要混合
	Renderer::SetATCEnable(false); // 或者 SetBlendState(m_BlendState)
	for (auto obj : overlayQueue)
		obj->Draw();

	// 恢复 3D 投影和深度写入，如果下一帧还会用到
	Renderer::SetWorldViewProjection3D();
	Renderer::SetDepthEnable(true);
}