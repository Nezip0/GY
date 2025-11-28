#include "mouseSwipeInput.h"
#include <algorithm> 
#include <iostream>

MouseSwipeInput& MouseSwipeInput::Instance()
{
    static MouseSwipeInput inst;
    return inst;
}

MouseSwipeInput::MouseSwipeInput() = default;
MouseSwipeInput::~MouseSwipeInput() = default;

void MouseSwipeInput::Initialize(std::function<Vector3(int, int)> unproject)
{
    m_unproject = std::move(unproject);
}

void MouseSwipeInput::SetSamplingInterval(float seconds)
{
    m_samplingInterval = seconds;
}
void MouseSwipeInput::SetMinRecordDistance(float dist)
{
    m_minDistance = dist;
}
void MouseSwipeInput::SetMaxPointCount(size_t maxPts)
{
    m_maxPoints = maxPts;
}
void MouseSwipeInput::SetSmoothingAlpha(float alpha)
{
    m_smoothingAlpha = alpha;
}

void MouseSwipeInput::Update()
{
    Mouse_SetMode(MOUSE_POSITION_MODE_ABSOLUTE);

    Mouse_State ms;
    Mouse_GetState(&ms);

    if (ms.leftButton && !m_prevState.leftButton)
    {
        OnMouseDown(ms.x, ms.y);
    }
    else if (ms.leftButton && m_prevState.leftButton)
    {
        OnMouseMove(ms.x, ms.y);
    }
    else if (!ms.leftButton && m_prevState.leftButton)
    {
        OnMouseUp(ms.x, ms.y);
    }

    m_prevState = ms;
}

void MouseSwipeInput::OnMouseDown(int sx, int sy)
{
    if (!m_unproject) return;
    float now = Timer::Instance().GetTotalTime();

    Clear();
    m_isDragging = true;
    m_lastRecordTime = now;
    Vector3 w = m_unproject(sx, sy);
    m_rawPoints.push_back(w);
    m_lastRecordPos = w;
}

void MouseSwipeInput::OnMouseMove(int sx, int sy)
{
    if (!m_unproject) return;
    if (!m_isDragging) return;
    float now = Timer::Instance().GetTotalTime();
    Vector3 w = m_unproject(sx, sy);

    if ((now - m_lastRecordTime) >= m_samplingInterval
        && (w - m_lastRecordPos).length() >= m_minDistance)
    {
        appendRawPoint(w, now);
    }
}

void MouseSwipeInput::OnMouseUp(int sx, int sy)
{
    if (!m_unproject) return;
    if (!m_isDragging) return;
    float now = Timer::Instance().GetTotalTime();
    Vector3 w = m_unproject(sx, sy);
    appendRawPoint(w, now);
    m_isDragging = false;
	m_justFinished = true;
}

const std::deque<Vector3>& MouseSwipeInput::GetRawPoints() const
{
    return m_rawPoints;
}

const std::deque<Vector3>& MouseSwipeInput::GetSmoothedPoints()
{
    if (m_smoothedDirty) regenerateSmoothed();
    return m_smoothedPoints;
}

Vector3 MouseSwipeInput::GetSwipeDirection() const
{
    if (m_rawPoints.size() < 2)
        return Vector3{ 0,0,0 };
    return m_rawPoints.back() - m_rawPoints.front();
}

void MouseSwipeInput::Clear()
{
    m_rawPoints.clear();
    m_smoothedPoints.clear();
    m_smoothedDirty = false;
    m_isDragging = false;
}

void MouseSwipeInput::appendRawPoint(const Vector3& w, float now)
{
    if (m_rawPoints.size() >= m_maxPoints)
        m_rawPoints.pop_front();
    m_rawPoints.push_back(w);

    m_lastRecordTime = now;
    m_lastRecordPos = w;
    m_smoothedDirty = true;
}

void MouseSwipeInput::regenerateSmoothed()
{
    m_smoothedPoints.clear();
    if (m_rawPoints.empty()) return;

    m_smoothedPoints.push_back(m_rawPoints.front());

    for (size_t i = 1; i < m_rawPoints.size(); ++i) 
    {
        Vector3 prev = m_smoothedPoints.back();
        Vector3 target = m_rawPoints[i];
        Vector3 smooth = prev + (target - prev) * m_smoothingAlpha;
        m_smoothedPoints.push_back(smooth);
        if (m_smoothedPoints.size() > m_maxPoints)
            m_smoothedPoints.pop_front();
    }

    m_smoothedDirty = false;
}
