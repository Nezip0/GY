#pragma once
#include "renderer.h"
#include "gameObject.h"

#define TRAIL_LENGTH 30

class Trail : public GameObject
{
private:
	ID3D11Buffer* g_VertexBuffer = nullptr;
	ID3D11ShaderResourceView* g_TextureSRV = nullptr;

	const Vector3* m_targetPosition = nullptr;
	Vector3  g_Position[TRAIL_LENGTH];
	float m_width = 0.1f;
	void SetTrailPosition(const Vector3& pos);

	bool m_active = true;

public:
	void Init() override;
	void Uninit() override;
	void Update() override;
	void Draw() override;

	void SetWidth(float width) { m_width = width; }

	void SetTargetPosition(const Vector3& targetPos)
	{
		m_targetPosition = &targetPos;
	}

	void SetActive(bool active) { m_active = active; }	
	bool IsActive() const { return m_active; }
};