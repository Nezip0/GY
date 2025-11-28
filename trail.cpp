#include "trail.h"
#include "renderer.h"
#include "manager.h"
#include "scene.h"
#include "camera.h"
#include <iostream>

void Trail::Init()
{
    D3D11_BUFFER_DESC bd{};
    bd.Usage = D3D11_USAGE_DYNAMIC;
    bd.ByteWidth = sizeof(VERTEX_3D) * 2 * TRAIL_LENGTH;
    bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    Renderer::GetDevice()->CreateBuffer(&bd, nullptr, &g_VertexBuffer);

    g_TextureSRV = Renderer::LoadTextureFromFile(L"asset\\texture\\techTrail.png");

    D3D11_RASTERIZER_DESC desc = {};
    desc.CullMode = D3D11_CULL_NONE;
    desc.FillMode = D3D11_FILL_SOLID;

    D3D11_BLEND_DESC blendDesc = {};
    blendDesc.AlphaToCoverageEnable = FALSE;
    blendDesc.IndependentBlendEnable = FALSE;

    auto& rt = blendDesc.RenderTarget[0];
    rt.BlendEnable = TRUE;
    rt.SrcBlend = D3D11_BLEND_ONE;
    rt.DestBlend = D3D11_BLEND_ONE;
    rt.BlendOp = D3D11_BLEND_OP_ADD;
    rt.SrcBlendAlpha = D3D11_BLEND_ONE;
    rt.DestBlendAlpha = D3D11_BLEND_ONE;
    rt.BlendOpAlpha = D3D11_BLEND_OP_ADD;
    rt.RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;


    if (m_targetPosition)
    {
        for (int i = 0; i < TRAIL_LENGTH; ++i)
        {
            g_Position[i] = *m_targetPosition;
        }
    }
}

// 释放资源
void Trail::Uninit()
{
    if (g_VertexBuffer) { g_VertexBuffer->Release();   g_VertexBuffer = nullptr; }
    if (g_TextureSRV) { g_TextureSRV->Release();     g_TextureSRV = nullptr; }
}

// 外部每帧“打点”用
void Trail::SetTrailPosition(const Vector3& pos)
{
    for (int i = TRAIL_LENGTH - 1; i > 0; --i)
    {
        g_Position[i] = g_Position[i - 1];
    }
    g_Position[0] = pos;

}

void Trail::Update()
{
	if (m_targetPosition && m_active)
	{
		SetTrailPosition(*m_targetPosition);
	}
}

// 绘制逻辑：用 Vector3 做所有运算
void Trail::Draw()
{
    if (!m_active) return;

    auto dc = Renderer::GetDeviceContext();
    Renderer::SetRenderStateTransparent();
    Renderer::SetWorldMatrix(XMMatrixIdentity());

    // 映射顶点缓冲
    D3D11_MAPPED_SUBRESOURCE msr{};
    dc->Map(g_VertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);
    auto verts = reinterpret_cast<VERTEX_3D*>(msr.pData);

    // 预先拿一次摄像机前向并做水平化
    Camera* camera = Manager::GetScene()->GetGameObject<Camera>();
    Vector3 forward = camera->GetCameraDirection(m_Position);

    for (int i = 0; i < TRAIL_LENGTH; ++i)
    {
        float u = float(i) / float(TRAIL_LENGTH - 1);

        // 拖尾方向取相邻两个点
        Vector3 trailDir = (i < TRAIL_LENGTH - 1)
            ? (g_Position[i] - g_Position[i + 1])
            : (g_Position[i - 1] - g_Position[i]);
        trailDir.normalize();

        // 叉乘出侧向向量，并归一化
        Vector3 side = Vector3::Cross(trailDir, forward);
        side.normalize();

        // 上/下两顶点
        Vector3 up = g_Position[i] + side * (m_width * 0.5f);
        Vector3 down = g_Position[i] - side * (m_width * 0.5f);

        float alpha = m_Color.w * (1.0f - u);
        XMFLOAT4 finalColor = { m_Color.x, m_Color.y, m_Color.z, alpha };

        // 写入缓冲
        verts[2 * i].Position = { up.x, up.y, up.z };   
        verts[2 * i].Normal = { 0,0,1 };
        verts[2 * i].Diffuse = finalColor;
        verts[2 * i].TexCoord = { u, 0 };

        verts[2 * i + 1].Position = { down.x, down.y, down.z };
        verts[2 * i + 1].Normal = { 0,0,1 };
        verts[2 * i + 1].Diffuse = finalColor;
        verts[2 * i + 1].TexCoord = { u, 1 };
    }

    dc->Unmap(g_VertexBuffer, 0);

    // 绑定 & 绘制
    UINT stride = sizeof(VERTEX_3D), offset = 0;
    dc->IASetVertexBuffers(0, 1, &g_VertexBuffer, &stride, &offset);
    dc->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    dc->PSSetShaderResources(0, 1, &g_TextureSRV);

    MATERIAL mat{};
    mat.Diffuse = m_Color;
    mat.TextureEnable = true;
    Renderer::SetMaterial(mat);

    dc->Draw(TRAIL_LENGTH * 2, 0);
}
