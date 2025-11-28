#include "swipeMover.h"
#include <algorithm>

void SwipeMover::SetPath(const std::vector<Vector3>& path, float speed)
{
    m_Path = path;
    m_Speed = speed;
    m_SegmentIndex = 0;
    m_SegmentTimer = 0.0f;
    m_CurrentForce = Vector3{ 0, 0, 0 };

    if (m_Path.size() >= 2)
    {
        m_SegmentTimer = 0.0f;
        m_SegmentIndex = 0;

        Vector3 dir = m_Path[1] - m_Path[0];
        float len = dir.length();
        if (len > 1e-4f)
        {
            m_CurrentForce = dir.normalized() * (len * m_Speed);
            m_SegmentDuration = std::clamp(len / m_Speed, 0.05f, 0.15f);
        }
    }
}

void SwipeMover::Update(float dt)
{
    if (m_SegmentIndex + 1 >= m_Path.size())
    {
        m_CurrentForce = Vector3{ 0, 0, 0 }; 
        return;
    }

    m_SegmentTimer += dt;

    if (m_SegmentTimer >= m_SegmentDuration)
    {
        m_SegmentIndex++;
        m_SegmentTimer = 0.0f;

        if (m_SegmentIndex + 1 < m_Path.size())
        {
            Vector3 dir = m_Path[m_SegmentIndex + 1] - m_Path[m_SegmentIndex];
            float len = dir.length();

            if (len > 1e-4f)
            {
                m_CurrentForce = dir.normalized() * (len * m_Speed);
                m_SegmentDuration = std::clamp(len / m_Speed, 0.05f, 0.15f);
            }
            else
            {
                Update(0.0f); 
            }
        }
        else
        {
            m_CurrentForce = Vector3{ 0, 0, 0 };
        }
    }
}

Vector3 SwipeMover::GetCurrentForce() const
{
    return m_CurrentForce;
}

bool SwipeMover::IsMoving() const
{
    return m_SegmentIndex + 1 < m_Path.size();
}
