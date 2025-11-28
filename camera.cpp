#include "main.h"
#include "renderer.h"
#include "camera.h"
#include "manager.h"
#include "player.h"
#include "input.h"
#include "scene.h"
#include "vector3.h"

void Camera::Init()
{
    m_Position = Vector3(0.0f, 1.0f, -5.0f);
    m_Rotation = Vector3(0.0f, 0.0f, 0.0f);
}

void Camera::Uninit()
{
}


float Clamp(float value, float minVal, float maxVal)
{
    if (value < minVal) return minVal;
    if (value > maxVal) return maxVal;
    return value;
}

void Camera::Update() 
{
    if (Input::GetKeyPress(VK_LEFT)) m_Rotation.y -= 0.02f;
    if (Input::GetKeyPress(VK_RIGHT)) m_Rotation.y += 0.02f;
    if (Input::GetKeyPress(VK_UP)) m_Rotation.x = Clamp(m_Rotation.x - 0.02f, -XM_PIDIV2 + 0.1f, XM_PIDIV2 - 0.1f);
    if (Input::GetKeyPress(VK_DOWN)) m_Rotation.x = Clamp(m_Rotation.x + 0.02f, -XM_PIDIV2 + 0.1f, XM_PIDIV2 - 0.1f);

    Player* player = Manager::GetScene()->GetGameObject<Player>();
    Vector3 pPos = player->GetPosition();

    Vector3 upOffset = { 0.0f, m_Height, 0.0f };

    float cosPitch = cosf(m_Rotation.x);
    float sinPitch = sinf(m_Rotation.x);
    float cosYaw = cosf(m_Rotation.y);
    float sinYaw = sinf(m_Rotation.y);

    Vector3 offset;
    offset.x = -m_Radius * cosPitch * sinYaw;
    offset.y = m_Radius * sinPitch;
    offset.z = -m_Radius * cosPitch * cosYaw;

    Vector3 camPos = pPos + upOffset + offset;
    m_Position = camPos;

    XMVECTOR eye = XMLoadFloat3((XMFLOAT3*)&camPos);
	Vector3 targtPos = pPos + upOffset;
    XMVECTOR target = XMLoadFloat3((XMFLOAT3*)&targtPos);
    XMVECTOR up = XMVectorSet(0, 1, 0, 0);
    m_View = XMMatrixLookAtLH(eye, target, up);

    Renderer::SetViewMatrix(m_View);
}


void Camera::Draw()
{
    m_Projection = XMMatrixPerspectiveFovLH
    (
        1.0f,
        (float)SCREEN_WIDTH / SCREEN_HEIGHT,
        1.0f,
        1000.0f
    );
    Renderer::SetProjectionMatrix(m_Projection);
    Renderer::SetCameraPosition(m_Position);
}

Vector3 Camera::GetCameraDirection(Vector3& pos) const
{
    Vector3 dir = m_Position - pos;
    if (dir.length() < 1e-4f)
        return Vector3(0, 0, 1);

    return dir.normalized();
}
