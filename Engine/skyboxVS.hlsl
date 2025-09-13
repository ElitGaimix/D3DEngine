cbuffer MatrixBuffer
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
};

struct VertexInputType
{
    float3 position : POSITION;
};

struct PixelInputType
{
    float4 position : SV_POSITION;
    float3 texCoord : TEXCOORD0;
};

PixelInputType SkyboxVertexShader(VertexInputType input)
{
    PixelInputType output;
    float4 pos = float4(input.position, 1.0f);
    matrix viewMatrixNoTranslation = viewMatrix;
    viewMatrixNoTranslation._41 = 0.0f;
    viewMatrixNoTranslation._42 = 0.0f;
    viewMatrixNoTranslation._43 = 0.0f;
    output.position = mul(pos, viewMatrixNoTranslation);
    output.position = mul(output.position, projectionMatrix);
    output.texCoord = input.position; // Passe les coordonnées du vertex comme coordonnées de texture
    return output;
}
