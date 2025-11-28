
#include "main.h"
#include "renderer.h"
#include "meshField.h"
#include "timer.h"

float g_FieldHeight[21][21] = 
{
	{ 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 4.0f, 5.0f, 5.0f, 5.0f, 5.0f, 5.0f, 5.0f, 6.0f, 4.0f, 5.0f, 6.0f, 6.0f, 6.0f, 7.0f, 6.0f, 6.0f, 5.0f, 0.0f },
	{ 0.0f, 4.0f, 2.0f, 1.0f, 3.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 5.0f },
	{ 0.0f, 0.0f, 5.0f, 5.0f, 5.0f, 7.0f, 3.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f },
	{ 4.0f, 0.0f, 0.0f, 4.0f, 5.0f, 6.0f, 7.0f, 3.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f },
	{ 5.0f, 0.0f, 0.0f, 4.0f, 5.0f, 5.0f, 4.0f, 3.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 5.0f },
	{ 0.0f, 0.0f, 7.0f, 2.0f, 4.0f, 3.0f, 3.0f, 3.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f },
	{ 6.0f, 0.0f, 0.0f, 6.0f, 2.0f, 4.0f, 4.0f, 2.0f, 3.0f, 2.0f, 1.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f },
	{ 0.0f, 5.0f, 0.0f, 0.0f, 6.0f, 2.0f, 3.0f, 2.0f, 1.0f, 2.0f, 1.0f, 1.0f, 1.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 4.0f },
	{ 0.0f, 0.0f, 6.0f, 2.0f, 0.0f, 1.0f, 0.0f, 2.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f },
	{ 5.0f, 0.0f, 0.0f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f },
	{ 0.0f, 6.0f, 0.0f, 0.0f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f },
	{ 7.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 7.0f, 0.0f, 0.0f, 5.0f },
	{ 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 6.0f, 0.0f, 0.0f },
	{ 7.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 6.0f, 0.0f, 0.0f },
	{ 7.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 1.0f, 1.0f, 1.0f, 0.0f, 7.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
	{ 1.0f, 2.0f, 1.0f, 1.0f, 1.0f, 0.0f, 7.0f, 0.0f, 0.0f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 2.0f },
	{ 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 7.0f, 0.0f, 0.0f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 1.0f },
	{ 1.0f, 1.0f, 0.0f, 6.0f, 0.0f, 0.0f, 5.0f, 4.0f, 5.0f, 6.0f, 7.0f, 5.0f, 5.0f, 5.0f, 4.0f, 6.0f, 5.0f, 4.0f, 5.0f, 5.0f },
	{ 5.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f },
};

void MeshField::Init()
{
	{
		for (int x = 0; x <= 20; x++)
		{
			for (int z = 0; z <= 20; z++)
			{
				float base = g_FieldHeight[x][z] * 0.3f;
				m_BaseHeight[x][z] = base;

				m_Vertex[x][z].Position = XMFLOAT3((x - 10) * 5.0f, base, (z - 10) * -5.0f);
				m_Vertex[x][z].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
				m_Vertex[x][z].Diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
				m_Vertex[x][z].TexCoord = XMFLOAT2(x * 0.5f, z * 0.5f);
			}
		}

		for (int x = 1; x < 20; x++)
		{
			for (int z = 1; z < 20; z++)
			{
				Vector3 vx, vz, vn;

				vx.x = m_Vertex[x + 1][z].Position.x - m_Vertex[x - 1][z].Position.x;
				vx.y = m_Vertex[x + 1][z].Position.y - m_Vertex[x - 1][z].Position.y;
				vx.z = m_Vertex[x + 1][z].Position.z - m_Vertex[x - 1][z].Position.z;

				vz.x = m_Vertex[x][z - 1].Position.x - m_Vertex[x][z + 1].Position.x;
				vz.y = m_Vertex[x][z - 1].Position.y - m_Vertex[x][z + 1].Position.y;
				vz.z = m_Vertex[x][z - 1].Position.z - m_Vertex[x][z + 1].Position.z;


				vn = Vector3::Cross(vz, vx);

				vn.normalize();

				m_Vertex[x][z].Normal.x = vn.x;
				m_Vertex[x][z].Normal.y = vn.y;
				m_Vertex[x][z].Normal.z = vn.z;
			}
		}


		D3D11_BUFFER_DESC bd{};
		bd.Usage = D3D11_USAGE_DYNAMIC;
		bd.ByteWidth = sizeof(VERTEX_3D) * 21 * 21;
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

		D3D11_SUBRESOURCE_DATA sd{};
		sd.pSysMem = m_Vertex;

		HRESULT hr = Renderer::GetDevice()->CreateBuffer(&bd, &sd, &m_VertexBuffer);
		assert(SUCCEEDED(hr) && m_VertexBuffer);
	}


	{
		unsigned int index[(22 * 2) * 20 - 2 ];

		int i = 0;
		for (int x = 0; x < 20; x++)
		{
			for (int z = 0; z < 21; z++)
			{
				index[i] = x * 21 + z;
				i++;

				index[i] = (x + 1) * 21 + z;
				i++;
			}

			if (x == 19)
				break;

			index[i] = (x + 1) * 21 + 20;
			i++;

			index[i] = (x + 1) * 21;
			i++;
		}

		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_DEFAULT;
		bd.ByteWidth = sizeof(unsigned int) * ((22 * 2) * 20 - 2);
		bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
		bd.CPUAccessFlags = 0;

		D3D11_SUBRESOURCE_DATA sd;
		ZeroMemory(&sd, sizeof(sd));
		sd.pSysMem = index;

		Renderer::GetDevice()->CreateBuffer(&bd, &sd, &m_IndexBuffer);
	}



	// �e�N�X�`���ǂݍ���
	TexMetadata metadata;
	ScratchImage image;
	LoadFromWICFile(L"asset\\texture\\water.jpg", WIC_FLAGS_NONE, &metadata, image);
	CreateShaderResourceView(Renderer::GetDevice(), image.GetImages(), image.GetImageCount(), metadata, &m_Texture);
	assert(m_Texture);

	Renderer::CreateVertexShader(&m_VertexShader, &m_VertexLayout, "shader\\disneyPBRVS.cso");
	Renderer::CreatePixelShader(&m_PixelShader, "shader\\disneyPBRPS.cso");

}

void MeshField::Uninit()
{

	m_VertexBuffer->Release();
	m_Texture->Release();

	if (m_VertexLayout)   m_VertexLayout->Release();
	if (m_VertexShader)  m_VertexShader->Release();
	if (m_PixelShader)   m_PixelShader->Release();

}

void MeshField::Update()
{
	const float time = Timer::Instance().GetTotalTime();

	constexpr float dx = 5.0f;
	constexpr float dz = 5.0f;

	struct Wave { float A, kx, kz, w, ph; };
	const Wave waves[] = {
		{ 0.20f,  0.25f,  0.10f,  1.2f, 0.0f }, 
		{ 0.10f,  0.60f, -0.15f,  2.0f, 1.8f },
		{ 0.06f, -0.30f,  0.55f,  3.2f, 0.6f }, 
	};

	const bool useRadialRipple = true;
	const DirectX::XMFLOAT2 rippleCenter = { 0.0f, 0.0f }; 
	const float rippleAmp = 0.08f;
	const float rippleK = 0.35f;
	const float rippleW = 2.4f;
	const float rippleDamp = 0.02f;

	for (int x = 0; x <= 20; ++x)
	{
		for (int z = 0; z <= 20; ++z)
		{
			XMFLOAT3& p = m_Vertex[x][z].Position;
			const float xw = p.x;
			const float zw = p.z;

			float h = m_BaseHeight[x][z];

			float add = 0.0f;
			for (const auto& wv : waves)
				add += wv.A * sinf(wv.kx * xw + wv.kz * zw - wv.w * time + wv.ph);

			if (useRadialRipple)
			{
				const float rx = xw - rippleCenter.x;
				const float rz = zw - rippleCenter.y;
				const float r = sqrtf(rx * rx + rz * rz);
				add += rippleAmp * sinf(r * rippleK - rippleW * time) * expf(-rippleDamp * r);
			}

			p.y = h + add;
		}
	}

	for (int x = 1; x < 20; ++x)
	{
		for (int z = 1; z < 20; ++z)
		{
			const float hl = m_Vertex[x - 1][z].Position.y;
			const float hr = m_Vertex[x + 1][z].Position.y;
			const float hf = m_Vertex[x][z + 1].Position.y;
			const float hb = m_Vertex[x][z - 1].Position.y;

			const float dHx = (hr - hl) / (2.0f * dx);
			const float dHz = (hf - hb) / (2.0f * dz);

			Vector3 n(-dHx, 1.0f, -dHz);
			n.normalize();
			m_Vertex[x][z].Normal = XMFLOAT3(n.x, n.y, n.z);
		}
	}
	for (int i = 0; i <= 20; ++i)
	{
		m_Vertex[i][0].Normal = m_Vertex[i][1].Normal;
		m_Vertex[i][20].Normal = m_Vertex[i][19].Normal;
		m_Vertex[0][i].Normal = m_Vertex[1][i].Normal;
		m_Vertex[20][i].Normal = m_Vertex[19][i].Normal;
	}

	D3D11_MAPPED_SUBRESOURCE mapped{};
	HRESULT hr = Renderer::GetDeviceContext()->Map(
		m_VertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);

	if (SUCCEEDED(hr)) {
		memcpy(mapped.pData, m_Vertex, sizeof(m_Vertex));
		Renderer::GetDeviceContext()->Unmap(m_VertexBuffer, 0);
	}
}


void MeshField::Draw()
{

	Renderer::GetDeviceContext()->IASetInputLayout(m_VertexLayout);

	Renderer::GetDeviceContext()->VSSetShader(m_VertexShader, NULL, 0);
	Renderer::GetDeviceContext()->PSSetShader(m_PixelShader, NULL, 0);

	XMMATRIX world, scale, rot, trans;
	scale = XMMatrixScaling(1.0f, 1.0f, 1.0f);
	rot = XMMatrixRotationRollPitchYaw(0.0f, 0.0f, 0.0f);
	trans = XMMatrixTranslation(0.0f, 0.0f, 0.0f);

	world = scale * rot * trans;

	Renderer::SetWorldMatrix(world);

	MATERIAL material{};
	material.Diffuse = XMFLOAT4(1, 1, 1, 1);
	material.TextureEnable = true;
	Renderer::SetMaterial(material);

	UINT stride = sizeof(VERTEX_3D);
	UINT offset = 0;
	Renderer::GetDeviceContext()->IASetVertexBuffers(0, 1, &m_VertexBuffer, &stride, &offset);
	Renderer::GetDeviceContext()->IASetIndexBuffer(m_IndexBuffer, DXGI_FORMAT_R32_UINT, 0);

	Renderer::GetDeviceContext()->PSSetShaderResources(0, 1, &m_Texture);

	Renderer::GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	Renderer::GetDeviceContext()->DrawIndexed((22 * 2) * 20 - 2, 0, 0);

}

float MeshField::GetHeight(Vector3 Position) const
{
	int x, z;

	// ブロック番号算出
	x = Position.x / 5.0f + 10.0f;
	z = Position.z / -5.0f + 10.0f;

	XMFLOAT3 pos0, pos1, pos2, pos3;

	pos0 = m_Vertex[x][z].Position;
	pos1 = m_Vertex[x + 1][z].Position;
	pos2 = m_Vertex[x][z + 1].Position;
	pos3 = m_Vertex[x + 1][z + 1].Position;

	Vector3 v12, v1p;
	v12.x = pos2.x - pos1.x;
	v12.y = pos2.y - pos1.y;
	v12.z = pos2.z - pos1.z;

	v1p.x = Position.x - pos1.x;
	v1p.y = Position.y - pos1.y;
	v1p.z = Position.z - pos1.z;

	// 外積
	float cy = v12.z * v1p.x - v12.x * v1p.z;

	float py;
	Vector3 n;
	if (cy > 0.0f)
	{
		// 左上ポリゴン
		Vector3 v10;
		v10.x = pos0.x - pos1.x;
		v10.y = pos0.y - pos1.y;
		v10.z = pos0.z - pos1.z;

		// 外積
		n = Vector3::Cross(v10, v12);
	}
	else
	{
		// 右下ポリゴン
		Vector3 v13;
		v13.x = pos3.x - pos1.x;
		v13.y = pos3.y - pos1.y;
		v13.z = pos3.z - pos1.z;

		// 外積
		n = Vector3::Cross(v12, v13);
	}

	// 高さ取得
	py = -((Position.x - pos1.x) * n.x
		   + (Position.z - pos1.z) * n.z) / n.y + pos1.y;

	return py;
}

bool MeshField::SampleHeightNormal(const Vector3& Position, float& outHeight, Vector3& outNormal) const
{
	int x = static_cast<int>(Position.x / 5.0f + 10.0f);
	int z = static_cast<int>(Position.z / -5.0f + 10.0f);

	if (x < 0 || z < 0 || x >= 20 || z >= 20)
		return false;

	const XMFLOAT3& p00 = m_Vertex[x][z].Position;
	const XMFLOAT3& p10 = m_Vertex[x + 1][z].Position;
	const XMFLOAT3& p01 = m_Vertex[x][z + 1].Position;
	const XMFLOAT3& p11 = m_Vertex[x + 1][z + 1].Position;

	Vector3 v12{ p01.x - p10.x, p01.y - p10.y, p01.z - p10.z };
	Vector3 v1p{ Position.x - p10.x, Position.y - p10.y, Position.z - p10.z };
	float cy = v12.z * v1p.x - v12.x * v1p.z;

	Vector3 n;
	if (cy > 0.0f) {
		Vector3 v10{ p00.x - p10.x, p00.y - p10.y, p00.z - p10.z };
		n = Vector3::Cross(v10, v12);
	}
	else {
		Vector3 v13{ p11.x - p10.x, p11.y - p10.y, p11.z - p10.z };
		n = Vector3::Cross(v12, v13);
	}
	n.normalize();

	float py = -((Position.x - p10.x) * n.x + (Position.z - p10.z) * n.z) / n.y + p10.y;

	outHeight = py;
	outNormal = n;
	return true;
}


