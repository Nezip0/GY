#pragma once
#include <chrono>

class Timer
{
public:
    static Timer& Instance()
    {
        static Timer instance;
        return instance;
    }

    void Init()
    {
        m_lastTime = Clock::now();
        m_deltaTime = 0.0f;
    }

    void Tick()
    {
        auto now = Clock::now();
        std::chrono::duration<float> delta = now - m_lastTime;
        m_deltaTime = delta.count();
        m_lastTime = now;
    }

    float GetDeltaTime() const { return m_deltaTime; }

    float GetTotalTime() const
    {
        std::chrono::duration<float> total = Clock::now() - m_startTime;
        return total.count();
    }

private:
    using Clock = std::chrono::high_resolution_clock;
    Timer()
        : m_startTime(Clock::now()), m_lastTime(m_startTime), m_deltaTime(0.0f)
    {}
    ~Timer() = default;

    Timer(const Timer&) = delete;
    Timer& operator=(const Timer&) = delete;

    Clock::time_point m_startTime;
    Clock::time_point m_lastTime;
    float             m_deltaTime;
};
