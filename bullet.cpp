#include "bullet.h"
#include "modelRenderer.h"
#include "input.h"
#include "manager.h"
#include "camera.h"
#include "enemy.h"
#include "effect2D.h"
#include "scene.h"

#include "bullet.h"
#include "score.h"

void Bullet::Init()
{
	m_ModelRenderer = new ModelRenderer();
	m_ModelRenderer->Load("asset\\model\\bullet.obj");

	Renderer::CreateVertexShader(&m_VertexShader, &m_VertexLayout, "shader\\UnlitTextureVS.cso");
	Renderer::CreatePixelShader(&m_PixelShader, "shader\\UnlitTexturePS.cso");

	m_BulletTrail = Manager::GetScene()->AddGameObject<Trail>({ 0,0,0 }, RenderQueue::Transparent);
	m_BulletTrail->SetColor({ 1, 1, 1, 0.5f });
	m_BulletTrail->SetWidth(0.5f);
	m_BulletTrail->SetTargetPosition(m_Position);
	m_BulletTrail->SetActive(false);
}

void Bullet::Uninit()
{
	delete m_ModelRenderer;

	if (m_VertexLayout)   m_VertexLayout->Release();
	if (m_VertexShader)  m_VertexShader->Release();
	if (m_PixelShader)   m_PixelShader->Release();
}
void Bullet::Update()
{
	m_Position += m_Velocity;

	if(m_Position.length() > 25.0f)
	{
		SetDestroy();
		m_BulletTrail->SetActive(false);
		m_BulletTrail->SetDestroy();
	}

	m_BulletTrail->SetActive(true);

	std::vector<Enemy*> enemies = Manager::GetScene()->GetGameObjectArray<Enemy>();
	for (auto& enemy : enemies)
	{
		Vector3 d = enemy->GetPosition() - m_Position;
		float length = d.length();
		if (length < 1.0f)
		{
			{
				auto effect = Manager::GetScene()->AddGameObject<Effect2D>();
				effect->SetTexturePath(L"asset\\texture\\explosion.png");
				effect->SetDuration(0.25f);
				effect->SetFrameCount(4, 4);
				effect->SetSize(1.5f, 1.5f);
				effect->Init();
				effect->SetPosition(m_Position);
				effect->SetRenderQueue(RenderQueue::Transparent);
			}

			enemy->SetDestroy();
			SetDestroy();
			m_BulletTrail->SetActive(false);
			m_BulletTrail->SetDestroy();
			Manager::GetScene()->GetGameObject<Score>()->AddScore(10);
			return;
		}
	}
}


void Bullet::Draw()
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