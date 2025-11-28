#include "sky.h"
#include "modelRenderer.h"
#include "input.h"
#include "manager.h"
#include "camera.h"

void Sky::Init()
{
	m_ModelRenderer = new ModelRenderer();
	m_ModelRenderer->Load("asset\\model\\starsky.obj");

	Renderer::CreateVertexShader(&m_VertexShader, &m_VertexLayout, "shader\\UnlitTextureVS.cso");
	Renderer::CreatePixelShader(&m_PixelShader, "shader\\UnlitTexturePS.cso");

	m_Scale = { 800.0f, 800.0f, 800.0f };
}

void Sky::Uninit()
{
	delete m_ModelRenderer;

	if (m_VertexLayout)   m_VertexLayout->Release();
	if (m_VertexShader)  m_VertexShader->Release();
	if (m_PixelShader)   m_PixelShader->Release();
}
void Sky::Update()
{

}


void Sky::Draw()
{
	Renderer::GetDeviceContext()->IASetInputLayout(m_VertexLayout);

	Renderer::GetDeviceContext()->VSSetShader(m_VertexShader, NULL, 0);
	Renderer::GetDeviceContext()->PSSetShader(m_PixelShader, NULL, 0);

	XMMATRIX world, scale, rot, trans;
	scale = XMMatrixScaling(m_Scale.x, m_Scale.y, m_Scale.z);
	rot = XMMatrixRotationRollPitchYaw(m_Rotation.x, m_Rotation.y, m_Rotation.z);
	trans = XMMatrixTranslation(m_Position.x, m_Position.y, m_Position.z);

	world = scale * rot * trans;

	Renderer::SetWorldMatrix(world);

	m_ModelRenderer->Draw();
}