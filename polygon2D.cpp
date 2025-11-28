// polygon.cpp
#include "polygon2D.h"
#include "renderer.h"

void Polygon2D::Init(float x, float y, float width, float height, const wchar_t* texturePath)
{
	// 设置基本属性
	m_Position = Vector3(x, y, 0.0f);
	m_Scale = Vector3(width, height, 1.0f);

	// 构建顶点（左上为原点）
	float px = m_Position.x;
	float py = m_Position.y;
	float w = m_Scale.x;
	float h = m_Scale.y;

	VERTEX_3D vertex[4];
	vertex[0] = { {px,     py,     0.0f}, {}, {1,1,1,1}, {0,0} };
	vertex[1] = { {px + w, py,     0.0f}, {}, {1,1,1,1}, {1,0} };
	vertex[2] = { {px,     py + h, 0.0f}, {}, {1,1,1,1}, {0,1} };
	vertex[3] = { {px + w, py + h, 0.0f}, {}, {1,1,1,1}, {1,1} };

	// 创建顶点缓冲
	D3D11_BUFFER_DESC bd{};
	bd.Usage = D3D11_USAGE_DEFAULT;
	bd.ByteWidth = sizeof(vertex);
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;

	D3D11_SUBRESOURCE_DATA initData{};
	initData.pSysMem = vertex;

	HRESULT hr = Renderer::GetDevice()->CreateBuffer(&bd, &initData, &m_VertexBuffer);
	assert(SUCCEEDED(hr));

	// 加载纹理
	m_Texture = Renderer::LoadTextureFromFile(texturePath);
	assert(m_Texture != nullptr);

	// 创建 shader
	Renderer::CreateVertexShader(&m_VertexShader, &m_VertexLayout, "shader\\UnlitTextureVS.cso");
	Renderer::CreatePixelShader(&m_PixelShader, "shader\\UnlitTexturePS.cso");

	SetRenderQueue(RenderQueue::Overlay);
}

void Polygon2D::Init()
{
	float x = m_Position.x;
	float y = m_Position.y;
	float w = m_Scale.x;
	float h = m_Scale.y;

	float hw = w * 0.5f;
	float hh = h * 0.5f;

	VERTEX_3D vertex[4];
	vertex[0] = { {x - hw, y - hh, 0.0f}, {}, m_Color, {0,0} };
	vertex[1] = { {x + hw, y - hh, 0.0f}, {}, m_Color, {1,0} };
	vertex[2] = { {x - hw, y + hh, 0.0f}, {}, m_Color, {0,1} };
	vertex[3] = { {x + hw, y + hh, 0.0f}, {}, m_Color, {1,1} };

	D3D11_BUFFER_DESC bd{};
	bd.Usage = D3D11_USAGE_DEFAULT;
	bd.ByteWidth = sizeof(vertex);
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;

	D3D11_SUBRESOURCE_DATA initData{};
	initData.pSysMem = vertex;

	HRESULT hr = Renderer::GetDevice()->CreateBuffer(&bd, &initData, &m_VertexBuffer);
	assert(SUCCEEDED(hr));

	m_Texture = Renderer::LoadTextureFromFile(L"asset\\texture\\field.jpg");
	assert(m_Texture != nullptr);

	Renderer::CreateVertexShader(&m_VertexShader, &m_VertexLayout, "shader\\UnlitTextureVS.cso");
	Renderer::CreatePixelShader(&m_PixelShader, "shader\\UnlitTexturePS.cso");

	SetRenderQueue(RenderQueue::Overlay);
}

void Polygon2D::Uninit()
{
	if (m_Texture)       m_Texture->Release();
	if (m_VertexLayout)   m_VertexLayout->Release();
	if (m_VertexShader)  m_VertexShader->Release();
	if (m_PixelShader)   m_PixelShader->Release();
	if (m_VertexBuffer)  m_VertexBuffer->Release();
}

void Polygon2D::Update()
{}

void Polygon2D::Draw()
{
	Renderer::GetDeviceContext()->IASetInputLayout(m_VertexLayout);

	// 着色器设定
	Renderer::GetDeviceContext()->VSSetShader(m_VertexShader, NULL, 0);
	Renderer::GetDeviceContext()->PSSetShader(m_PixelShader, NULL, 0);

	Renderer::SetWorldViewProjection2D();

	XMMATRIX world, scale, rot, trans;
	scale = XMMatrixScaling(1.0f, 1.0f, 1.0f);
	rot = XMMatrixRotationRollPitchYaw(0.0f, 0.0f, 0.0f);
	trans = XMMatrixTranslation(0.0f, 0.0f, 0.0f);

	world = scale * rot * trans;

	Renderer::SetWorldMatrix(world);


	MATERIAL mat{};
	mat.Diffuse = m_Color;
	mat.TextureEnable = true;
	Renderer::SetMaterial(mat);

	UINT stride = sizeof(VERTEX_3D);
	UINT offset = 0;
	Renderer::GetDeviceContext()->IASetVertexBuffers(0, 1, &m_VertexBuffer, &stride, &offset);
	Renderer::GetDeviceContext()->PSSetShaderResources(0, 1, &m_Texture);
	Renderer::GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	Renderer::GetDeviceContext()->Draw(4, 0);
	
}