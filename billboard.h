#pragma once
#include "renderer.h"
#include "gameObject.h"
#include <string>

class Billboard : public GameObject 
{
protected:
    ID3D11Buffer* m_VertexBuffer = nullptr;
    ID3D11VertexShader* m_VertexShader = nullptr;
    ID3D11PixelShader* m_PixelShader = nullptr;
    ID3D11InputLayout* m_VertexLayout = nullptr;
    ID3D11ShaderResourceView* m_Texture = nullptr;

    std::wstring m_TexturePath = L"asset\\texture\\defaultParticle.png";
    float        m_Width = 1.0f;
    float        m_Height = 1.0f;

    bool m_Active = true;

    virtual void CreateVertexBuffer(D3D11_USAGE usage, UINT cpuAccessFlags);

public:
    Billboard() = default;

    Billboard(const std::wstring& texturePath,
        float width = 1.0f, float height = 1.0f)
        : m_TexturePath(texturePath)
        , m_Width(width)
        , m_Height(height)
    {}

    virtual void Init() override;
    virtual void Uninit() override;
    virtual void Update() override {}
    virtual void Draw() override;

    void SetTexturePath(const std::wstring& path)
    {
        if (m_TexturePath == path) return;
        m_TexturePath = path;
        Uninit();
        Init();
    }
	void SetSize(float width, float height) { m_Width = width; m_Height = height; }
	void SetActive(bool active) { m_Active = active; }
	bool IsActive() const { return m_Active; }

	ID3D11ShaderResourceView* GetTexture() const { return m_Texture; }
	ID3D11Buffer* GetVertexBuffer() const { return m_VertexBuffer; }
};
