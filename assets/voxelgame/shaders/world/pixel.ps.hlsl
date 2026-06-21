Texture2DArray blocks : register(t0);
SamplerState samp : register(s0);

struct PSInput {
    float4 pos : SV_POSITION;
    float4 color : COLOR0;
    float3 normal : NORMAL0;
    float3 fragPos : TEXCOORD0;
    float2 fragUV : TEXCOORD1;
    nointerpolation uint fragTexID : TEXCOORD2; // 🔥 important
};

float4 main(PSInput input) : SV_TARGET {
    float3 coord = float3(input.fragUV, input.fragTexID);
    float4 color = blocks.Sample(samp, coord);
    //color = float4(1.0, 1.0, 1.0, 1.0);
    return color;
}
