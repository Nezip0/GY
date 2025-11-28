#include "billboard.h"
#include "camera.h"
#include "manager.h"
#include "scene.h"

void Billboard::CreateVertexBuffer(D3D11_USAGE usage, UINT cpuAccessFlags)
{
    float hw = m_Width * 0.5f, hh = m_Height * 0.5f;
    VERTEX_3D vb[4] = {
        {{-hw, +hh,0},{0,0,1},{1,1,1,1},{0,0}},
        {{+hw, +hh,0},{0,0,1},{1,1,1,1},{1,0}},
        {{-hw, -hh,0},{0,0,1},{1,1,1,1},{0,1}},
        {{+hw, -hh,0},{0,0,1},{1,1,1,1},{1,1}},
    };

    D3D11_BUFFER_DESC bd{};
    bd.Usage = usage;
    bd.ByteWidth = sizeof(vb);
    bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bd.CPUAccessFlags = cpuAccessFlags;

    D3D11_SUBRESOURCE_DATA sd{ vb };
    Renderer::GetDevice()->CreateBuffer(&bd, &sd, &m_VertexBuffer);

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


}

void Billboard::Init() 
{
    CreateVertexBuffer(D3D11_USAGE_DEFAULT, 0);

    Renderer::CreateVertexShader(&m_VertexShader, &m_VertexLayout, "shader\\UnlitTextureVS.cso");
    Renderer::CreatePixelShader(&m_PixelShader, "shader\\UnlitTexturePS.cso");

    m_Texture = Renderer::LoadTextureFromFile(m_TexturePath);

    D3D11_RASTERIZER_DESC desc = {};
    desc.CullMode = D3D11_CULL_NONE;
    desc.FillMode = D3D11_FILL_SOLID;
}

void Billboard::Uninit()
{
    if (m_Texture)     m_Texture->Release();
    if (m_VertexLayout) m_VertexLayout->Release();
    if (m_VertexShader) m_VertexShader->Release();
    if (m_PixelShader)  m_PixelShader->Release();
    if (m_VertexBuffer) m_VertexBuffer->Release();
}

void Billboard::Draw() 
{
    if (!m_Active) return;

    auto dc = Renderer::GetDeviceContext();

    dc->IASetInputLayout(m_VertexLayout);
    dc->VSSetShader(m_VertexShader, nullptr, 0);
    dc->PSSetShader(m_PixelShader, nullptr, 0);

    Camera* cam = Manager::GetScene()->GetGameObject<Camera>();
    XMMATRIX view = cam->GetViewMatrix();

    view.r[3] = XMVectorSet(0, 0, 0, 1);

    XMMATRIX rot = XMMatrixInverse(nullptr, view);

    XMMATRIX world =
        XMMatrixScaling(m_Scale.x, m_Scale.y, m_Scale.z) *
        rot * XMMatrixTranslation(m_Position.x, m_Position.y, m_Position.z);

    Renderer::SetWorldMatrix(world);

    MATERIAL mat{};
    mat.Diffuse = m_Color;
    mat.TextureEnable = true;
    Renderer::SetMaterial(mat);

    UINT stride = sizeof(VERTEX_3D), offset = 0;
    dc->IASetVertexBuffers(0, 1, &m_VertexBuffer, &stride, &offset);
    dc->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    dc->PSSetShaderResources(0, 1, &m_Texture);

    dc->Draw(4, 0);
}
