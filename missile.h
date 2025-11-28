#pragma once
#include "bullet.h"

enum class MissileMode
{
    Parabolic,
    SpiralParabola
};

class Missile : public Bullet
{
private:
    MissileMode m_Mode = MissileMode::Parabolic;
    float       m_TravelTime = 1.0f;
    float       m_ElapsedTime = 0.0f;

    Vector3     m_StartPos;
    Vector3     m_V0;
    Vector3     m_Gravity{ 0.0f, -9.8f, 0.0f };

    float       m_Radius = 1.0f;
    float       m_AngularSpeed = 10.0f;
    Vector3     m_Forward;
    Vector3     m_Right;
    Vector3     m_Up;

public:
    virtual void Init() override;
    virtual void Update() override;

    void LaunchParabolic(const Vector3& startPos,
        const Vector3& targetPos,
        float travelTime)
    {
        m_Mode = MissileMode::Parabolic;
        m_StartPos = startPos;
        m_TravelTime = travelTime;
        m_ElapsedTime = 0.0f;

        Vector3 to = targetPos - startPos;
        float T = travelTime;
        m_V0.x = to.x / T;
        m_V0.z = to.z / T;
        m_V0.y = (to.y - 0.5f * m_Gravity.y * T * T) / T;

        SetPosition(startPos);
    }

    void LaunchSpiralParabola(const Vector3& startPos,
        const Vector3& targetPos,
        float travelTime,
        float radius,
        float angularSpeed)
    {
        m_Mode = MissileMode::SpiralParabola;
        m_StartPos = startPos;
        m_TravelTime = travelTime;
        m_ElapsedTime = 0.0f;

        m_Radius = radius;
        m_AngularSpeed = angularSpeed;

        Vector3 to = targetPos - startPos;
        float T = travelTime;
        m_V0.x = to.x / T;
        m_V0.z = to.z / T;
        m_V0.y = (to.y - 0.5f * m_Gravity.y * T * T) / T;

        m_Forward = m_V0;
        m_Forward.normalize();

        Vector3 worldUp{ 0,1,0 };
        m_Right = Vector3::Cross(worldUp, m_Forward);
        m_Right.normalize();
        m_Up = Vector3::Cross(m_Forward, m_Right);
        m_Up.normalize();

        SetPosition(startPos);
    }
};