#include "score.h"
#include "renderer.h"
#include <string>
#include <vector>
#include <cassert>

static constexpr int MAX_DIGITS = 10;
static constexpr float DIGIT_U_SIZE = 1.0f / 10.0f;

void Score::Init()
{
    m_Score = 0;
    m_HighScore = 0;

    m_Texture = Renderer::LoadTextureFromFile(L"asset\\texture\\number.png");
    assert(m_Texture);

    Renderer::CreateVertexShader(&m_VertexShader, &m_VertexLayout, "shader\\UnlitTextureVS.cso");
    Renderer::CreatePixelShader(&m_PixelShader, "shader\\UnlitTexturePS.cso");

    D3D11_BUFFER_DESC bd{};
    bd.Usage = D3D11_USAGE_DYNAMIC;
    bd.ByteWidth = sizeof(VERTEX_3D) * 4 * MAX_DIGITS;
    bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    HRESULT hr = Renderer::GetDevice()->CreateBuffer(&bd, nullptr, &m_VertexBuffer);
    assert(SUCCEEDED(hr));

    SetRenderQueue(RenderQueue::Overlay);
}

void Score::Draw()
{
    std::string s = std::to_string(m_Score);
    int digitCount = (int)s.size();
    if (digitCount > MAX_DIGITS) digitCount = MAX_DIGITS;

    std::vector<VERTEX_3D> verts;
    verts.reserve(4 * digitCount);

    float w = m_Scale.x;
    float h = m_Scale.y;
    float totalW = w * digitCount;
    float leftStart = m_Position.x - totalW * 0.5f;

    for (int i = 0; i < digitCount; ++i)
    {
        int d = s[i] - '0';
        float x0 = leftStart + w * i;
        float x1 = x0 + w;
        float y0 = m_Position.y - h * 0.5f;
        float y1 = y0 + h;

        float u0 = d * DIGIT_U_SIZE;
        float u1 = u0 + DIGIT_U_SIZE;
        float v0 = 0.0f;
        float v1 = 1.0f;

        verts.push_back({ {x0, y0, 0}, {}, m_Color, {u0, v0} });
        verts.push_back({ {x1, y0, 0}, {}, m_Color, {u1, v0} });
        verts.push_back({ {x0, y1, 0}, {}, m_Color, {u0, v1} });
        verts.push_back({ {x1, y1, 0}, {}, m_Color, {u1, v1} });
    }

    D3D11_MAPPED_SUBRESOURCE mapped;
    auto ctx = Renderer::GetDeviceContext();
    ctx->Map(m_VertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    memcpy(mapped.pData, verts.data(), sizeof(VERTEX_3D) * verts.size());
    ctx->Unmap(m_VertexBuffer, 0);

    ctx->IASetInputLayout(m_VertexLayout);
    ctx->VSSetShader(m_VertexShader, NULL, 0);
    ctx->PSSetShader(m_PixelShader, NULL, 0);

    Renderer::SetWorldViewProjection2D();
    MATERIAL mat{};
    mat.Diffuse = m_Color;
    mat.TextureEnable = true;
    Renderer::SetMaterial(mat);

    UINT stride = sizeof(VERTEX_3D);
    UINT offset = 0;
    ctx->IASetVertexBuffers(0, 1, &m_VertexBuffer, &stride, &offset);
    ctx->PSSetShaderResources(0, 1, &m_Texture);
    ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

    ctx->Draw((UINT)verts.size(), 0);
}
