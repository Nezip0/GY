#include "missile.h"
#include "manager.h"
#include "effect2D.h"
#include "scene.h"
#include "timer.h"

void Missile::Init()
{
    Bullet::Init();
}

void Missile::Update()
{
    float dt = Timer::Instance().GetDeltaTime();
    m_ElapsedTime += dt;

    float t = m_ElapsedTime / m_TravelTime;
    if (t > 1.0f) t = 1.0f;

    Vector3 p_par = m_StartPos
        + m_V0 * m_ElapsedTime
        + m_Gravity * (0.5f * m_ElapsedTime * m_ElapsedTime);

    Vector3 finalPos;
    if (m_Mode == MissileMode::Parabolic)
    {
        finalPos = p_par;
    }
    else
    {
        float angle = m_AngularSpeed * m_ElapsedTime;
        Vector3 p_spiral = m_Right * (m_Radius * cosf(angle))
            + m_Up * (m_Radius * sinf(angle));
        finalPos = p_par + p_spiral;
    }

    SetPosition(finalPos);

    if (t >= 1.0f || finalPos.y < 0.0f)
    {
        auto effect = Manager::GetScene()->AddGameObject<Effect2D>();
        effect->SetTexturePath(L"asset\\texture\\explosion.png");
        effect->SetDuration(0.25f);
        effect->SetFrameCount(4, 4);
        effect->SetSize(1.5f, 1.5f);
        effect->Init();
        effect->SetPosition(finalPos);
        effect->SetRenderQueue(RenderQueue::Transparent);

        SetDestroy();
        return;
    }

    Bullet::Update();
}
