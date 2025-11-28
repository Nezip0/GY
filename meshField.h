#pragma once
#include "gameObject.h"

class MeshField : public GameObject
{

private:
	ID3D11Buffer*				m_VertexBuffer{};
	ID3D11Buffer*				m_IndexBuffer{};
	ID3D11ShaderResourceView*	m_Texture{};

	VERTEX_3D					m_Vertex[21][21]{};
	float     m_BaseHeight[21][21];

	ID3D11VertexShader* m_VertexShader;
	ID3D11PixelShader* m_PixelShader;
	ID3D11InputLayout* m_VertexLayout;

public:
	void Init() override;
	void Uninit() override;
	void Update() override;
	void Draw() override;
	float GetHeight(Vector3 Position) const;
	bool SampleHeightNormal(const Vector3& pos, float& height, Vector3& normal) const;
};