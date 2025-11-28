#pragma once
#include "vector3.h"
#include <vector>

class SwipeMover
{
public:
    void SetPath(const std::vector<Vector3>& path, float speed);
    void Update(float dt);

    Vector3 GetCurrentForce() const;
    bool IsMoving() const;

private:
    std::vector<Vector3> m_Path;
    int m_SegmentIndex = 0;

    float m_SegmentTimer = 0.0f;
    float m_SegmentDuration = 0.0f;
    float m_Speed = 0.4f;

    Vector3 m_CurrentForce = Vector3{ 0, 0, 0 };
};
