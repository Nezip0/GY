#pragma once
#include "renderer.h"
#include "gameObject.h"
#include "swipeMover.h"
#include <string>

class Player : public GameObject
{
private:

	ID3D11VertexShader* m_VertexShader;
	ID3D11PixelShader* m_PixelShader;
	ID3D11InputLayout* m_VertexLayout;

	class ModelRenderer* m_ModelRenderer;
	Vector3 m_Velocity{ 0.0f, 0.0f, 0.0f };
	Vector3 m_PrevPosition{ 0.0f, 0.0f, 0.0f };

	SwipeMover m_SwipeMover;
	Vector3 m_AccumulatedVelocity;
	float m_Mass = 1.0f; // 可配置质量
	float m_Damping = 0.95f;

	unsigned int m_Frame = 0;
	class Shadow* m_Shadow;
	//Class Audio* m_MoveSE;
	class AnimationModel* m_AnimationModel;
	std::string m_AnimationName;
	std::string m_AnimationNameNext;
	float m_AnimationBlendRate;
	

public:
	virtual void Init();
	virtual void Uninit();
	virtual void Update();
	virtual void Draw();

	LIGHT m_Light;

	void SetVelocity(Vector3& velocity) { m_Velocity = velocity; }
	Vector3 GetVelocity() const { return m_Velocity; }
};