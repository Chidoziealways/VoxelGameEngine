cbuffer GuiCB : register(b0)
{
    float4x4 projection;
}

struct VSInput {
    float2 pos : POSITION;
    float2 uv : TEXCOORD0;
};

struct VSOut {
    float4 pos : SV_POSITION;
    float2 uv : TEXCOORD0;
};

VSOut main (VSInput input) {
    VSOut result;
    result.pos = float4(input.pos, 1.0, 1.0);
    result.uv = input.uv;
    return result;
}
