#pragma once
#include "renderer.h"
#include "gameObject.h"

class Polygon2D : public GameObject
{
protected:
	ID3D11Buffer* m_VertexBuffer;
	ID3D11VertexShader* m_VertexShader;
	ID3D11PixelShader* m_PixelShader;
	ID3D11InputLayout* m_VertexLayout;

	ID3D11ShaderResourceView* m_Texture;

public:
	void Init(float x, float y, float width, float height, const wchar_t* texturePath);
	virtual void Init();
	virtual void Uninit();
	virtual void Update();
	virtual void Draw();
};