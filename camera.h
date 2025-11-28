#pragma once
#include "renderer.h"
#include "gameObject.h"

class Camera : public GameObject
{
private:
	XMMATRIX m_Projection;
	XMMATRIX m_View;

	//Vector3 m_Position{ 0.0f,1.0f,-5.0f };
	Vector3 m_Target{ 0.0f,0.0f,0.0f };

	float m_Radius = 5.0f;
	float m_Height = 2.0f; 

public:

	virtual void Init();
	virtual void Uninit();
	virtual void Update();
	virtual void Draw();

	Vector3 GetCameraDirection(Vector3& pos) const;
};