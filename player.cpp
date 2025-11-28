#include "player.h"
#include "modelRenderer.h"
#include "input.h"
#include "manager.h"
#include "camera.h"
#include "bullet.h"
#include "scene.h"
#include "missile.h"
#include "enemy.h"
#include "timer.h"
#include "mouseSwipeInput.h"
#include "shadow.h"
#include "animationModel.h"
#include <algorithm>
#include "meshField.h"


void Player::Init()
{
	//m_ModelRenderer = new ModelRenderer();
	//m_ModelRenderer->Load("asset\\model\\swimring.obj");

	Renderer::CreateVertexShader(&m_VertexShader, &m_VertexLayout, "shader\\disneyPBRVS.cso");
	Renderer::CreatePixelShader(&m_PixelShader, "shader\\disneyPBRPS.cso");

	m_Light.Position = XMFLOAT4(2.0f, 5.0f, 0.0f,0.0f);
    m_Light.Diffuse = XMFLOAT4(8.0f, 8.0f, 8.0f, 1.0f);
    m_Light.Ambient = XMFLOAT4(0.5f, 0.5f, 0.6f, 1.0f);
    m_Light.Direction = XMFLOAT4(0.2f, -1.0f, 0.0f, 0.0f);
    m_Light.PointLightParam = XMFLOAT4(1.0f, 0.01f, 0.01f, 0.0f);
    m_Light.SkyColor = XMFLOAT4(0.70, 0.80, 1.00, 1.0);
    m_Light.GroundColor = XMFLOAT4(0.00, 0.90, 0.60, 1.0);
    m_Light.GroundNormal = XMFLOAT4(0, 1, 0, 0); 

    Renderer::SetParameter(XMFLOAT4(0.2f, 0.1f, 0.2f, 0.0f));

    
	m_AnimationModel = new AnimationModel();
	m_AnimationModel->Load("asset\\model\\Akai.fbx");
	m_AnimationModel->LoadAnimation("asset\\model\\Akai_Idle.fbx", "Idle");
	m_AnimationModel->LoadAnimation("asset\\model\\Akai_Run.fbx", "Run");

	m_AnimationName = "Idle";
	m_AnimationNameNext = "Run";
	m_AnimationBlendRate = 0.0f;

    m_Frame = 0;

}

void Player::Uninit()
{
	delete m_ModelRenderer;

	if (m_VertexLayout)   m_VertexLayout->Release();
	if (m_VertexShader)  m_VertexShader->Release();
	if (m_PixelShader)   m_PixelShader->Release();
}

void Player::Update()
{
    float dt = Timer::Instance().GetDeltaTime();
    static float time = 0.0f;
    time += dt;

    float floatAmplitude = 0.085f;
    float floatSpeed = 1.7f;
    m_Position.y += sinf(time * floatSpeed) * floatAmplitude * 0.075f;
    m_Rotation.z = sinf(time * floatSpeed * 0.5f)*0.1f;


    m_PrevPosition = m_Position;

    Camera* camera = Manager::GetScene()->GetGameObject<Camera>();
    float camYaw = camera->GetRotation().y; 

    Vector3 forward = {
        sinf(camYaw),
        0.0f,
        cosf(camYaw)
    };
    Vector3 right = {
        forward.z,
        0.0f,
        -forward.x
    };

    const float speed = 0.1f;
    Vector3 moveDir{ 0, 0, 0 };
    if (Input::GetKeyPress('W')) moveDir += forward;
    if (Input::GetKeyPress('S')) moveDir -= forward;
    if (Input::GetKeyPress('D')) moveDir += right;
    if (Input::GetKeyPress('A')) moveDir -= right;

    if (XMVectorGetX(XMVector3LengthSq(XMLoadFloat3((XMFLOAT3*)&moveDir))) > 1e-4f)
    {
        XMVECTOR norm = XMVector3Normalize(XMLoadFloat3((XMFLOAT3*)&moveDir));
        XMStoreFloat3((XMFLOAT3*)&moveDir, norm);

        m_Position += moveDir * speed;

        float targetYaw = atan2f(moveDir.x, moveDir.z);
        float delta = targetYaw - m_Rotation.y;
        if (delta > XM_PI)  delta -= XM_2PI;
        if (delta < -XM_PI) delta += XM_2PI;
        m_Rotation.y += delta * 0.2f;

    }

    if (MouseSwipeInput::Instance().IsJustFinished())
    {
        const auto& swipePoints = MouseSwipeInput::Instance().GetSmoothedPoints();

        std::vector<Vector3> worldPath;
        Vector3 current = m_Position;

        for (size_t i = 1; i < swipePoints.size(); ++i)
        {
            Vector3 delta = swipePoints[i] - swipePoints[i - 1]; 
            Vector3 dir = forward * delta.y - right * delta.x;
            current += dir;
            worldPath.push_back(current);
        }

        if (worldPath.size() >= 2)
        {
            m_SwipeMover.SetPath(worldPath, 1.0f);
        }

        MouseSwipeInput::Instance().ClearJustFinished();
    }

    m_SwipeMover.Update(dt);

    Vector3 force = m_SwipeMover.GetCurrentForce();

    Vector3 acceleration = force / m_Mass;
    m_AccumulatedVelocity += acceleration * dt;

    m_AccumulatedVelocity *= m_Damping;

    m_Position += m_AccumulatedVelocity * dt;

    if (m_AccumulatedVelocity.lengthSquared() < 1e-4f)
        m_AccumulatedVelocity = Vector3{ 0, 0, 0 };

    if (force.lengthSquared() > 1e-4f)
    {
        float targetYaw = atan2f(force.x, force.z);
        float deltaYaw = targetYaw - m_Rotation.y;
        if (deltaYaw > XM_PI)  deltaYaw -= XM_2PI;
        if (deltaYaw < -XM_PI) deltaYaw += XM_2PI;
        m_Rotation.y += deltaYaw * 0.05f;
    }

    m_Velocity = (dt > 0.0f) ? (m_Position - m_PrevPosition) / dt : Vector3{ 0, 0, 0 };


    //==============
    MeshField* water = Manager::GetScene()->GetGameObject<MeshField>();
    if (water)
    {
        float waterH = 0.0f;
        Vector3 waterN;
        if (water->SampleHeightNormal(m_Position, waterH, waterN))
        {
            const float footOffset = 0.0f; 
            const float lerpRate = 10.0f;
            float targetY = waterH + footOffset;

            m_Position.y = std::lerp(m_Position.y, targetY, std::clamp(lerpRate * dt, 0.0f, 1.0f));
        }
    }
    //==============

    if (Input::GetKeyTrigger(VK_SPACE))
    {
        Vector3 bulletPos = m_Position + Vector3{ 0,1,0 } + forward * 0.5f;
        Bullet* bullet = Manager::GetScene()->AddGameObject<Bullet>();
        Vector3 bulletDir = GetDirection(Direction::Forward) * 0.5f;
        bullet->SetPosition(bulletPos);
        bullet->SetRotation(m_Rotation);
        bullet->SetVelocity(bulletDir);
    }

    {
        auto enemies = Manager::GetScene()->GetGameObjectArray<Enemy>();
        Enemy* nearest = nullptr;
        float minDistSq = FLT_MAX;
        for (auto e : enemies)
        {
            Vector3 d = e->GetPosition() - m_Position;
            float distSq = d.lengthSquared();
            if (distSq < minDistSq)
            {
                minDistSq = distSq;
                nearest = e;
            }
        }

        if (nearest)
        {
            if (Input::GetKeyTrigger('Q'))
            {
                auto missile = Manager::GetScene()->AddGameObject<Missile>();
                missile->Init();
                missile->LaunchParabolic(
                    m_Position + Vector3{ 0,2,0 },
                    nearest->GetPosition(),
                    /*travelTime=*/1.0f
                );
            }
            if (Input::GetKeyTrigger('E'))
            {
                auto missile = Manager::GetScene()->AddGameObject<Missile>();
                missile->Init();
                missile->LaunchSpiralParabola(
                    m_Position + Vector3{ 0,2,0 },
                    nearest->GetPosition(),
                    /*travelTime=*/1.5f,
                    /*radius=*/0.8f,
                    /*angularSpeed=*/4.0f
                );
            }
        }
    }

    
	//m_Shadow->SetPosition(m_Position);


    Vector3 planarDelta = m_Position - m_PrevPosition;
    planarDelta.y = 0.0f;

    float planarSpeed = (dt > 0.0f) ? (planarDelta.length() / dt) : 0.0f;

    // bool hasKeyInput = Input::GetKeyPress('W') || Input::GetKeyPress('A') || Input::GetKeyPress('S') || Input::GetKeyPress('D');
    // bool isMoving = hasKeyInput || (planarSpeed > 0.05f);

    bool isMoving = (planarSpeed > 0.05f);

    const char* desiredAnim = isMoving ? "Run" : "Idle";

    if (m_AnimationNameNext != desiredAnim)
    {
        m_AnimationName = m_AnimationNameNext;
        m_AnimationNameNext = desiredAnim;
        m_AnimationBlendRate = 0.0f;
    }

    m_AnimationModel->Update(
        m_AnimationName.c_str(),      // current
        m_Frame,
        m_AnimationNameNext.c_str(),  // next
        m_Frame,
        m_AnimationBlendRate          // 0~1
    );

    float blendSpeed = 4.0f;
    m_AnimationBlendRate += blendSpeed * dt;
    if (m_AnimationBlendRate > 1.0f) m_AnimationBlendRate = 1.0f;

    m_Frame++;
}



void Player::Draw()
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

    Renderer::SetLight(m_Light);

    m_AnimationModel->Draw();

	//m_ModelRenderer->Draw();
}