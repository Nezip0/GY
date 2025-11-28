#include "enemy.h"
#include "modelRenderer.h"
#include "input.h"
#include "manager.h"
#include "camera.h"
#include <random>
#include "meshField.h"
#include "timer.h"
#include <cmath>
#include "scene.h"

static inline float clampf(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }

void Enemy::Init()
{
	m_ModelRenderer = new ModelRenderer();
	m_ModelRenderer->Load("asset\\model\\swimring.obj");
	Renderer::CreateVertexShader(&m_VertexShader, &m_VertexLayout, "shader\\disneyPBRVS.cso");
	Renderer::CreatePixelShader(&m_PixelShader, "shader\\disneyPBRPS.cso");

	m_Light.Position = XMFLOAT4(2.0f, 5.0f, 0.0f, 0.0f);
	m_Light.Diffuse = XMFLOAT4(8.0f, 8.0f, 8.0f, 1.0f);
	m_Light.Ambient = XMFLOAT4(0.5f, 0.5f, 0.6f, 1.0f);
	m_Light.Direction = XMFLOAT4(0.2f, -1.0f, 0.0f, 0.0f);
	m_Light.PointLightParam = XMFLOAT4(1.0f, 0.01f, 0.01f, 0.0f);
	m_Light.SkyColor = XMFLOAT4(0.70, 0.80, 1.00, 1.0); 
	m_Light.GroundColor = XMFLOAT4(0.00, 0.90, 0.60, 1.0);
	m_Light.GroundNormal = XMFLOAT4(0, 1, 0, 0); 

	Renderer::SetParameter(XMFLOAT4(0.2f, 0.1f, 0.2f, 0.0f));

	std::mt19937 rng(reinterpret_cast<uintptr_t>(this));
	std::uniform_real_distribution<float> u(0.0f, DirectX::XM_2PI);
	m_BobPhase = u(rng); 
    m_Rotation.y = u(rng);
}

void Enemy::Uninit()
{
	delete m_ModelRenderer;

	if (m_VertexLayout)   m_VertexLayout->Release();
	if (m_VertexShader)  m_VertexShader->Release();
	if (m_PixelShader)   m_PixelShader->Release();
}

void Enemy::Update()
{
    const float dtRaw = Timer::Instance().GetDeltaTime();
    const float dt = clampf(dtRaw, 0.0f, 0.05f);

    MeshField* water = Manager::GetScene()->GetGameObject<MeshField>();
    if (water)
    {
        float waterH = 0.0f;
        Vector3 waterN;

        bool ok = false;
#if 1
        ok = water->SampleHeightNormal(m_Position, waterH, waterN);
#else
        auto H = [&](const Vector3& p) { return water->GetHeight(p); };
        const float R = 10.0f;
        float hx = (H(m_Position + Vector3{ R,0,0 }) - H(m_Position - Vector3{ R,0,0 })) / (2.0f * R);
        float hz = (H(m_Position + Vector3{ 0,0,R }) - H(m_Position - Vector3{ 0,0,R })) / (2.0f * R);
        waterN = Vector3(-hx, 1.0f, -hz).normalized();
        waterH = H(m_Position);
        ok = true;
#endif

        if (ok)
        {
            m_BobPhase += m_BobSpeed * dt;
            float bobY = std::sin(m_BobPhase) * m_BobAmp;

            float targetY = waterH + m_FootOffset + bobY;

            float kY = 10.0f;
            float cY = 2.0f * std::sqrt(kY);
            float dy = m_Position.y - targetY;
            float ay = -kY * dy - cY * m_VerticalVel;
            m_VerticalVel += ay * dt;
            m_Position.y += m_VerticalVel * dt;

            Vector3 swayNow{
                std::sin(m_BobPhase * 0.7f) * m_SwayAmp,
                0.0f,
                std::cos(m_BobPhase * 0.9f) * m_SwayAmp
            };
            m_Position += (swayNow - m_SwayLast);
            m_SwayLast = swayNow;

            float normalSmoothRate = 6.0f;
            float k = std::exp(-normalSmoothRate * dt);
            m_SmoothedNormal = waterN * (1.0f - k) + m_SmoothedNormal * k;
            m_SmoothedNormal.normalize();

            const Vector3 up(0, 1, 0);
            float tiltStrength = 0.25f;
            Vector3 blendedN = up * (1.0f - tiltStrength) + m_SmoothedNormal * tiltStrength;
            blendedN.normalize();

            float targetPitch = std::atan2(-blendedN.z, blendedN.y);
            float targetRoll = std::atan2(blendedN.x, blendedN.y);
            auto expTo = [](float cur, float target, float rate, float dt)
                {
                float kk = std::exp(-rate * dt);
                return target + (cur - target) * kk;
                };
            m_Rotation.x = expTo(m_Rotation.x, targetPitch, 3.0f, dt);
            m_Rotation.z = expTo(m_Rotation.z, targetRoll, 3.0f, dt);

            float yawSway = 0.15f * std::sin(m_BobPhase * 0.6f);
            //m_Rotation.y = expTo(m_Rotation.y, yawSway, 2.0f, dt);
        }
    }
}


void Enemy::Draw()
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