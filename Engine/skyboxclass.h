#pragma once
#include <d3d11.h>
#include <DirectXMath.h>
using namespace DirectX;

class SkyboxClass
{
private:
    struct VertexType { XMFLOAT3 position; };

public:
    SkyboxClass();
    ~SkyboxClass();

    bool Initialize(ID3D11Device*, const wchar_t*);
    void Shutdown();
    void Render(ID3D11DeviceContext*);

    int GetIndexCount() const;
    ID3D11ShaderResourceView* GetTexture() const;

private:
    bool InitializeBuffers(ID3D11Device*);
    void ShutdownBuffers();
    void RenderBuffers(ID3D11DeviceContext*);

    bool LoadTexture(ID3D11Device*, const wchar_t*);
    void ReleaseTexture();

private:
    ID3D11Buffer* m_vertexBuffer;
    ID3D11Buffer* m_indexBuffer;
    int m_vertexCount;
    int m_indexCount;
    ID3D11ShaderResourceView* m_Texture;
};
