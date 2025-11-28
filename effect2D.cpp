#include "effect2d.h"

void Effect2D::Init() 
{
    Renderer::CreateVertexShader(&m_VertexShader, &m_VertexLayout, "shader\\UnlitTextureVS.cso");
    Renderer::CreatePixelShader(&m_PixelShader,"shader\\UnlitTexturePS.cso");

    TexMetadata meta;
    ScratchImage img;
    LoadFromWICFile(m_TexturePath.c_str(), WIC_FLAGS_NONE, &meta, img);
    CreateShaderResourceView(
        Renderer::GetDevice(), img.GetImages(), img.GetImageCount(),
        meta, &m_Texture);

    CreateVertexBuffer(D3D11_USAGE_DYNAMIC,D3D11_CPU_ACCESS_WRITE);
}

void Effect2D::Update()
{
    if (!m_Active) return;
    m_Timer += 1.0f / 60.0f;
    if (m_Timer >= m_Duration)
    {
        SetDestroy();
        return;
    }

    int total = m_TileX * m_TileY;
    int cur = std::min(int((m_Timer / m_Duration) * total), total - 1);

    float fw = 1.0f / m_TileX, fh = 1.0f / m_TileY;
    int   ix = cur % m_TileX, iy = cur / m_TileX;
    float u0 = ix * fw, v0 = iy * fh, u1 = u0 + fw, v1 = v0 + fh;

    VERTEX_3D quad[4] = {
      {{-m_Width * 0.5f,+m_Height * 0.5f,0},{0,0,1},{1,1,1,1},{u0,v0}},
      {{+m_Width * 0.5f,+m_Height * 0.5f,0},{0,0,1},{1,1,1,1},{u1,v0}},
      {{-m_Width * 0.5f,-m_Height * 0.5f,0},{0,0,1},{1,1,1,1},{u0,v1}},
      {{+m_Width * 0.5f,-m_Height * 0.5f,0},{0,0,1},{1,1,1,1},{u1,v1}},
    };

    auto dc = Renderer::GetDeviceContext();
    D3D11_MAPPED_SUBRESOURCE M;
    dc->Map(m_VertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &M);
    memcpy(M.pData, quad, sizeof(quad));
    dc->Unmap(m_VertexBuffer, 0);
}
