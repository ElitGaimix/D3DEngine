cbuffer MatrixBuffer : register(b0)
{
    matrix view;
    matrix projection;
};

struct VS_INPUT
{
    float3 position : POSITION;
};

struct VS_OUTPUT
{
    float4 position : SV_POSITION;
    float3 texCoord : TEXCOORD;
};

VS_OUTPUT SkyboxVS(VS_INPUT input)
{
    VS_OUTPUT output;

    // Supprimer la translation de la caméra pour garder la skybox centrée
    matrix viewNoTranslation = view;
    viewNoTranslation._41 = 0;
    viewNoTranslation._42 = 0;
    viewNoTranslation._43 = 0;

    // Transformer le sommet en clip space
    float4 pos = mul(float4(input.position, 1.0f), viewNoTranslation);
    pos = mul(pos, projection);

    output.position = pos;
    output.texCoord = input.position;

    return output;
}
