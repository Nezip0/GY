#pragma once
#include "billboard.h"

class Effect2D : public Billboard {
    int   m_TileX, m_TileY;
    float m_Duration;
    float m_Timer = 0.0f;

public:
    void SetTexturePath(const std::wstring& path) { m_TexturePath = path; }
    void SetFrameCount(int tileX, int tileY) { m_TileX = tileX; m_TileY = tileY; }
    void SetDuration(float duration) { m_Duration = duration; }
    void SetSize(float width, float height) { m_Width = width; m_Height = height; }

    virtual void Init() override;
    virtual void Update() override;
};
