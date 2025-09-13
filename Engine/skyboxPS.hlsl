TextureCube skyboxTexture;
SamplerState SampleType;

struct PixelInputType
{
    float4 position : SV_POSITION;
    float3 texCoord : TEXCOORD0;
};

float4 SkyboxPixelShader(PixelInputType input) : SV_TARGET
{
    return skyboxTexture.Sample(SampleType, input.texCoord);
}
