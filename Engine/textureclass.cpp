////////////////////////////////////////////////////////////////////////////////
// Filename: textureclass.cpp
////////////////////////////////////////////////////////////////////////////////
#include "textureclass.h"


TextureClass::TextureClass()
{
	m_texture = 0;
}


TextureClass::TextureClass(const TextureClass& other)
{
}


TextureClass::~TextureClass()
{
}


bool TextureClass::Initialize(ID3D11Device* device, WCHAR* filename)
{
	HRESULT result;


	// Load the texture in.
	result = D3DX11CreateShaderResourceViewFromFile(device, filename, NULL, NULL, &m_texture, NULL);
	if(FAILED(result))
	{
		return false;
	}

	return true;
}

bool TextureClass::Initialize(ID3D11Device* device, float r, float g, float b, float a)
{
    // Load the texture in.
    m_texture = CreateColorTexture(device, r, g, b, a);

    return true;
}



ID3D11ShaderResourceView* TextureClass::CreateColorTexture(ID3D11Device* device, float r, float g, float b, float a)
{
    // Couleur unique en RGBA
    unsigned char color[4] = {
        (unsigned char)(r * 255.0f),
        (unsigned char)(g * 255.0f),
        (unsigned char)(b * 255.0f),
        (unsigned char)(a * 255.0f)
    };

    // Description de la texture 2D
    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = 1;
    desc.Height = 1;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_IMMUTABLE;  // pas besoin de la modifier
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

    // Données initiales (la couleur)
    D3D11_SUBRESOURCE_DATA initData = {};
    initData.pSysMem = color;
    initData.SysMemPitch = 4;  // 4 octets (RGBA)

    // Créer la texture
    ID3D11Texture2D* tex = nullptr;
    HRESULT hr = device->CreateTexture2D(&desc, &initData, &tex);
    if (FAILED(hr)) return nullptr;

    // Créer la SRV
    ID3D11ShaderResourceView* srv = nullptr;
    hr = device->CreateShaderResourceView(tex, nullptr, &srv);
    tex->Release();

    if (FAILED(hr)) return nullptr;
    return srv;
}



void TextureClass::Shutdown()
{
	// Release the texture resource.
	if(m_texture)
	{
		m_texture->Release();
		m_texture = 0;
	}

	return;
}


ID3D11ShaderResourceView* TextureClass::GetTexture()
{
	return m_texture;
}
