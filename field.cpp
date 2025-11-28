#include "field.h"

void Field::Init()
{
	VERTEX_3D vertex[4];
	vertex[0].Position = DirectX::XMFLOAT3(-10.0f, 0.0f, 10.0f);
	vertex[0].Normal = DirectX::XMFLOAT3(0, 1, 0);
	vertex[0].Diffuse = DirectX::XMFLOAT4(1, 1, 1, 1);
	vertex[0].TexCoord = DirectX::XMFLOAT2(0, 0);

	vertex[1].Position = DirectX::XMFLOAT3(10.0f, 0.0f, 10.0f);
	vertex[1].Normal = DirectX::XMFLOAT3(0, 1, 0);
	vertex[1].Diffuse = DirectX::XMFLOAT4(1, 1, 1, 1);
	vertex[1].TexCoord = DirectX::XMFLOAT2(1, 0);

	vertex[2].Position = DirectX::XMFLOAT3(-10.0f, 0.0f, -10.0f);
	vertex[2].Normal = DirectX::XMFLOAT3(0, 1, 0);
	vertex[2].Diffuse = DirectX::XMFLOAT4(1, 1, 1, 1);
	vertex[2].TexCoord = DirectX::XMFLOAT2(0, 1);

	vertex[3].Position = DirectX::XMFLOAT3(10.0f, 0.0f, -10.0f);
	vertex[3].Normal = DirectX::XMFLOAT3(0, 1, 0);
	vertex[3].Diffuse = DirectX::XMFLOAT4(1, 1, 1, 1);
	vertex[3].TexCoord = DirectX::XMFLOAT2(1, 1);

	D3D11_BUFFER_DESC bd{};
	bd.Usage = D3D11_USAGE_DEFAULT;
	bd.ByteWidth = sizeof(vertex);
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	D3D11_SUBRESOURCE_DATA initData{};
	initData.pSysMem = vertex;
	HRESULT hr = Renderer::GetDevice()->CreateBuffer(&bd, &initData, &m_VertexBuffer);
	assert(SUCCEEDED(hr));

	TexMetadata metadata;
	ScratchImage image;
	LoadFromWICFile(L"asset\\texture\\field.jpg", WIC_FLAGS_NONE, &metadata, image);
	CreateShaderResourceView(Renderer::GetDevice(), image.GetImages(),
							 image.GetImageCount(), metadata, &m_Texture);
	assert(m_Texture);

	Renderer::CreateVertexShader(&m_VertexShader, &m_VertexLayout, "shader\\UnlitTextureVS.cso");
	Renderer::CreatePixelShader(&m_PixelShader, "shader\\UnlitTexturePS.cso");
}

void Field::Uninit()
{
	if (m_Texture)       m_Texture->Release();
	if (m_VertexLayout)   m_VertexLayout->Release();
	if (m_VertexShader)  m_VertexShader->Release();
	if (m_PixelShader)   m_PixelShader->Release();
	if (m_VertexBuffer)  m_VertexBuffer->Release();
}

void Field::Update()
{}

void Field::Draw()
{
	Renderer::GetDeviceContext()->IASetInputLayout(m_VertexLayout);

	Renderer::GetDeviceContext()->VSSetShader(m_VertexShader, NULL, 0);
	Renderer::GetDeviceContext()->PSSetShader(m_PixelShader, NULL, 0);

	XMMATRIX world, scale, rot, trans;
	scale = XMMatrixScaling(1.0f, 1.0f, 1.0f);
	rot = XMMatrixRotationRollPitchYaw(0.0f, 0.0f, 0.0f);
	trans = XMMatrixTranslation(0.0f, 0.0f, 0.0f);

	world = scale * rot * trans;

	Renderer::SetWorldMatrix(world);

	MATERIAL material{};
	material.Diffuse = XMFLOAT4(1, 1, 1, 1);
	material.TextureEnable = true;
	Renderer::SetMaterial(material);

	UINT stride = sizeof(VERTEX_3D);
	UINT offset = 0;
	Renderer::GetDeviceContext()->IASetVertexBuffers(0, 1, &m_VertexBuffer, &stride, &offset);

	Renderer::GetDeviceContext()->PSSetShaderResources(0, 1, &m_Texture);

	Renderer::GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	Renderer::GetDeviceContext()->Draw(4, 0);
}