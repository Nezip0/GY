#pragma once
#include "renderer.h"
#include "gameObject.h"
#include "trail.h"

class Bullet : public GameObject
{
private:

	ID3D11VertexShader* m_VertexShader;
	ID3D11PixelShader* m_PixelShader;
	ID3D11InputLayout* m_VertexLayout;

	class ModelRenderer* m_ModelRenderer;

	Vector3 m_Velocity{ 0.0f, 0.0f, 0.0f };
	Trail* m_BulletTrail;
public:
	virtual void Init();
	virtual void Uninit();
	virtual void Update();
	virtual void Draw();

	void SetVelocity(Vector3& velocity) { m_Velocity = velocity; }
	Vector3 GetVelocity() const { return m_Velocity; }
};