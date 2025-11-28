#pragma once
#include "vector3.h"
#include "renderer.h"

enum class Direction
{
	Forward,
	Backward,
	Right,
	Left,
	Up,
	Down
};

enum class RenderQueue
{
    Opaque,
    Transparent,
	Overlay
};


class GameObject
{
protected:
    bool m_Destroy = false;
    RenderQueue m_RenderQueue = RenderQueue::Opaque;

	Vector3 m_Position{ 0.0f,0.0f,0.0f };
	Vector3 m_Rotation{ 0.0f,0.0f,0.0f };
	Vector3 m_Scale{ 1.0f,1.0f,1.0f };
	XMFLOAT4 m_Color{ 1.0f, 1.0f, 1.0f, 1.0f };

public:
	virtual void Init() {}
	virtual void Uninit() {}
	virtual void Update() {}
	virtual void Draw() {}

	void SetDestroy() { m_Destroy = true; }
    bool Destroy()
    {
        if (m_Destroy)
        {
			Uninit();
            delete this;
            return true;
        }
        else
        {
			return false;
        }
    }

	void SetPosition(const Vector3& position) { m_Position = position; }
    Vector3 GetPosition() const { return m_Position;}
    const Vector3& GetPositionAdd() const { return m_Position; }

	void SetRotation(const Vector3& rotation) { m_Rotation = rotation; }
	Vector3 GetRotation() const { return m_Rotation; }
	const Vector3& GetRotationAdd() const { return m_Rotation; }

	void SetScale(const Vector3& scale) { m_Scale = scale; }
    Vector3 GetScale() const { return m_Scale; }
    const Vector3& GetScaleAdd() const { return m_Scale; }

	XMMATRIX GetWorldMatrix() const
	{
		XMMATRIX scale = XMMatrixScaling(m_Scale.x, m_Scale.y, m_Scale.z);
		XMMATRIX rotation = XMMatrixRotationRollPitchYaw(m_Rotation.x, m_Rotation.y, m_Rotation.z);
		XMMATRIX translation = XMMatrixTranslation(m_Position.x, m_Position.y, m_Position.z);
		return scale * rotation * translation;
	}

	XMMATRIX GetViewMatrix() const
	{
        return XMMatrixRotationRollPitchYaw(-m_Rotation.x, -m_Rotation.y, -m_Rotation.z) *
            XMMatrixTranslation(-m_Position.x, -m_Position.y, -m_Position.z);
	}

    Vector3 GetDirection(Direction dir) const
    {
        XMMATRIX rotMatrix = XMMatrixRotationRollPitchYaw(m_Rotation.x, m_Rotation.y, m_Rotation.z);

        XMVECTOR localDir;
        switch (dir)
        {
        case Direction::Forward:  localDir = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f); break;
        case Direction::Backward: localDir = XMVectorSet(0.0f, 0.0f, -1.0f, 0.0f); break;
        case Direction::Right:    localDir = XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f); break;
        case Direction::Left:     localDir = XMVectorSet(-1.0f, 0.0f, 0.0f, 0.0f); break;
        case Direction::Up:       localDir = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f); break;
        case Direction::Down:     localDir = XMVectorSet(0.0f, -1.0f, 0.0f, 0.0f); break;
        default:                  localDir = XMVectorZero(); break;
        }

        XMVECTOR worldDir = XMVector3TransformNormal(localDir, rotMatrix);

        Vector3 result;
        XMStoreFloat3((XMFLOAT3*)&result, worldDir);
        return result;
    }


    void SetRenderQueue(RenderQueue queue) { m_RenderQueue = queue; }
    RenderQueue GetRenderQueue() const { return m_RenderQueue; }

    bool IsTransparent() const { return m_RenderQueue == RenderQueue::Transparent; }
    float GetDistance(const Vector3& cameraPos) const
    {
        Vector3 diff = m_Position - cameraPos;
        return diff.lengthSquared();
    }

	XMFLOAT4 GetColor() const { return m_Color; }
	void SetColor(const XMFLOAT4& color) { m_Color = color; }
};