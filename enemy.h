#pragma once
#include "renderer.h"
#include "gameObject.h"

class Enemy : public GameObject
{
private:

	ID3D11VertexShader* m_VertexShader;
	ID3D11PixelShader* m_PixelShader;
	ID3D11InputLayout* m_VertexLayout;

	class ModelRenderer* m_ModelRenderer;

	LIGHT m_Light;

	Vector3 m_SmoothedNormal{ 0, 1, 0 };
	float   m_VerticalVel = 0.0f;
	float   m_FootOffset = 0.55f;

	float   m_BobPhase = 0.0f;
	float   m_BobSpeed = 1.5f; 
	float   m_BobAmp = 0.08f;

	float   m_SwaySpeed = 0.9f;
	float   m_SwayAmp = 0.10f;
	Vector3 m_SwayLast{ 0, 0, 0 }; 

public:
	virtual void Init();
	virtual void Uninit();
	virtual void Update();
	virtual void Draw();
};