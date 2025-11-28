#pragma once

#include <list>
#include <vector>
#include "gameObject.h"
#include "audio.h"

class Scene
{
private:
	std::list<GameObject*> g_GameObjects;
	std::vector<Audio*> g_AudioClips;

public:
	virtual void Init();
	virtual void Uninit();
	virtual void Update();
	virtual void Draw();

	Audio* AddAudio(const char* path)
	{
		Audio* audio = new Audio();
		audio->Load(path);
		g_AudioClips.push_back(audio);
		return audio;
	}

	template <typename T>
	T* AddGameObject()
	{
		T* gameObject = new T();
		gameObject->Init();
		g_GameObjects.push_back(gameObject);
		return gameObject;
	}

	template <typename T>
	T* GetGameObject()
	{
		for (auto& gameObject : g_GameObjects)
		{
			if (T* obj = dynamic_cast<T*>(gameObject))
			{
				return obj;
			}
		}
		return nullptr;
	}


	template <typename T>
	std::vector<T*> GetGameObjectArray()
	{
		std::vector<T*> finds;
		for (auto& gameObject : g_GameObjects)
		{
			T* find = dynamic_cast<T*>(gameObject);
			if (find != nullptr)
			{
				finds.push_back(find);
			}
		}
		return finds;
	}

	template <typename T>
	T* AddGameObject(const Vector3& pos, RenderQueue rq = RenderQueue::Opaque)
	{
		T* obj = new T();
		obj->Init();
		obj->SetPosition(pos);
		obj->SetRenderQueue(rq);
		g_GameObjects.push_back(obj);
		return obj;
	}

	template <typename T, typename... Args>
	T* AddGameObject(Args&&... args)
	{
		T* obj = new T();
		obj->Init(std::forward<Args>(args)...);
		g_GameObjects.push_back(obj);
		return obj;
	}
};