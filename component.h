#pragma once

class Component
{
protected:

	class  GameObject* m_GameObject = nullptr;

public:
	virtual ~Component() {}

	virtual void Init() {};
	virtual void Uninit() {};
	virtual void Update() {};
	virtual void Draw() {};
};