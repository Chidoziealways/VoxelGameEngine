Texture2D tex : register(t0);
SamplerState samp : register(s0);

struct PSInput {
    float4 position : SV_POSITION;
    float4 normal : NORMAL;
    float2 tex : TEXCOORD0;
};

float4 main(PSInput input) : SV_TARGET {
    float4 color = tex.Sample(samp, input.tex);
    return color;
}
