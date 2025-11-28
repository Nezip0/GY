#pragma once

#include <deque>
#include <functional>
#include "vector3.h"
#include "timer.h"
#include "mouse.h"  // 引入 mouse.h 模块

class MouseSwipeInput
{
public:
    // 单例接口
    static MouseSwipeInput& Instance();

    // 初始化：设置“屏幕坐标→世界坐标”的映射函数
    void Initialize(std::function<Vector3(int, int)> unproject);

    ///////////////////////////////////////////////////////////////////////////
    // 在 WndProc 里或内部驱动（内部使用）
    void OnMouseDown(int sx, int sy);
    void OnMouseMove(int sx, int sy);
    void OnMouseUp(int sx, int sy);

    ///////////////////////////////////////////////////////////////////////////
    // 配置接口
    ///////////////////////////////////////////////////////////////////////////
    void SetSamplingInterval(float seconds);   // 采样间隔 (秒)
    void SetMinRecordDistance(float dist);     // 最短记录距离 (世界单位)
    void SetMaxPointCount(size_t maxPts);      // 最大缓存点数
    void SetSmoothingAlpha(float alpha);       // 平滑系数

    ///////////////////////////////////////////////////////////////////////////
    // 手势更新：每帧调用，自动读取 mouse.h 并触发事件
    ///////////////////////////////////////////////////////////////////////////
    void Update();  // 读取 Mouse_State 并驱动 OnMouseDown/Move/Up

    ///////////////////////////////////////////////////////////////////////////
    // 角色 Update 里轮询
    ///////////////////////////////////////////////////////////////////////////
    const std::deque<Vector3>& GetRawPoints()      const;
    const std::deque<Vector3>& GetSmoothedPoints();
    Vector3                    GetSwipeDirection() const;

	bool IsJustFinished() const { return m_justFinished; }
	void ClearJustFinished() { m_justFinished = false; }

    // 手动清空所有历史记录
    void Clear();

private:
    MouseSwipeInput();
    ~MouseSwipeInput();
    MouseSwipeInput(const MouseSwipeInput&) = delete;
    MouseSwipeInput& operator=(const MouseSwipeInput&) = delete;

    bool m_justFinished = false;

    // 内部点追加与平滑重生
    void appendRawPoint(const Vector3& w, float now);
    void regenerateSmoothed();

    // 配置参数
    float                    m_samplingInterval = 0.05f;
    float                    m_minDistance = 20.0f;
    size_t                   m_maxPoints = 30;
    float                    m_smoothingAlpha = 0.3f;

    // 状态
    bool                     m_isDragging = false;
    float                    m_lastRecordTime = -1e8f;
    Vector3                  m_lastRecordPos = { 0,0,0 };

    // 原始与平滑后的点队列
    std::deque<Vector3>      m_rawPoints;
    std::deque<Vector3>      m_smoothedPoints;
    bool                     m_smoothedDirty = false;

    // 辅助：保存上一帧 Mouse_State
    Mouse_State              m_prevState = {};

    // 投影函数
    std::function<Vector3(int, int)> m_unproject;
};