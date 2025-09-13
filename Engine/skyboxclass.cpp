#include "skyboxclass.h"
#include <d3dx11tex.h> // Pour D3DX11CreateShaderResourceViewFromFile

SkyboxClass::SkyboxClass() :
    m_vertexBuffer(nullptr), m_indexBuffer(nullptr), m_Texture(nullptr), m_vertexCount(0), m_indexCount(0)
{
}

SkyboxClass::~SkyboxClass() {}

int SkyboxClass::GetIndexCount() const { return m_indexCount; }
ID3D11ShaderResourceView* SkyboxClass::GetTexture() const { return m_Texture; }

bool SkyboxClass::Initialize(ID3D11Device* device, const wchar_t* textureFilename)
{
    if (!InitializeBuffers(device)) return false;
    if (!LoadTexture(device, textureFilename)) return false;
    return true;
}

void SkyboxClass::Shutdown()
{
    ShutdownBuffers();
    ReleaseTexture();
}

void SkyboxClass::Render(ID3D11DeviceContext* deviceContext)
{
    RenderBuffers(deviceContext);
}

bool SkyboxClass::InitializeBuffers(ID3D11Device* device)
{
    VertexType vertices[] = {
        // Face arrière
        XMFLOAT3(-1.0f, -1.0f, -1.0f), // 0
        XMFLOAT3(1.0f, -1.0f, -1.0f),  // 1
        XMFLOAT3(-1.0f, 1.0f, -1.0f),  // 2
        XMFLOAT3(1.0f, 1.0f, -1.0f),   // 3

        // Face avant
        XMFLOAT3(-1.0f, -1.0f, 1.0f),  // 4
        XMFLOAT3(1.0f, -1.0f, 1.0f),   // 5
        XMFLOAT3(-1.0f, 1.0f, 1.0f),   // 6
        XMFLOAT3(1.0f, 1.0f, 1.0f)     // 7
    };
    m_vertexCount = 8;


    unsigned long indices[] = {
        // Face arrière
        0, 1, 2, 2, 1, 3,
        // Face avant
        4, 6, 5, 6, 7, 5,
        // Face gauche
        0, 2, 4, 4, 2, 6,
        // Face droite
        1, 5, 3, 3, 5, 7,
        // Face bas
        0, 4, 1, 1, 4, 5,
        // Face haut
        2, 3, 6, 6, 3, 7
    };
    m_indexCount = 36;

    D3D11_BUFFER_DESC vertexBufferDesc = { 0 };
    vertexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    vertexBufferDesc.ByteWidth = sizeof(VertexType) * m_vertexCount;
    vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    D3D11_SUBRESOURCE_DATA vertexData = { 0 };
    vertexData.pSysMem = vertices;
    if (FAILED(device->CreateBuffer(&vertexBufferDesc, &vertexData, &m_vertexBuffer))) return false;

    D3D11_BUFFER_DESC indexBufferDesc = { 0 };
    indexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    indexBufferDesc.ByteWidth = sizeof(unsigned long) * m_indexCount;
    indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    D3D11_SUBRESOURCE_DATA indexData = { 0 };
    indexData.pSysMem = indices;
    if (FAILED(device->CreateBuffer(&indexBufferDesc, &indexData, &m_indexBuffer))) return false;

    return true;
}

void SkyboxClass::ShutdownBuffers()
{
    if (m_indexBuffer) m_indexBuffer->Release();
    if (m_vertexBuffer) m_vertexBuffer->Release();
}

void SkyboxClass::RenderBuffers(ID3D11DeviceContext* deviceContext)
{
    unsigned int stride = sizeof(VertexType);
    unsigned int offset = 0;
    deviceContext->IASetVertexBuffers(0, 1, &m_vertexBuffer, &stride, &offset);
    deviceContext->IASetIndexBuffer(m_indexBuffer, DXGI_FORMAT_R32_UINT, 0);
    deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}

bool SkyboxClass::LoadTexture(ID3D11Device* device, const wchar_t* filename)
{
    return SUCCEEDED(D3DX11CreateShaderResourceViewFromFile(device, filename, nullptr, nullptr, &m_Texture, nullptr));
}

void SkyboxClass::ReleaseTexture()
{
    if (m_Texture) m_Texture->Release();
    m_Texture = nullptr;
}
