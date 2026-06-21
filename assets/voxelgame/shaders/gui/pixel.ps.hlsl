Texture2D tex : register(t0);
SamplerState samp : register(s0);

struct PSInput {
    float4 pos : SV_POSITION;
    float2 uv : TEXCOORD0;
};



float4 main(PSInput inp) : SV_TARGET {
    return tex.Sample(samp, inp.uv);
}
