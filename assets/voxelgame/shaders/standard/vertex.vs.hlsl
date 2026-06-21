#include "Common.hlsli"

struct VSInput {
    float3 position : POSITION;
    float3 normal : NORMAL;
    float2 tex : TEXCOORD0;
};

struct VSOutput {
    float4 position : SV_POSITION;
    float4 normal : NORMAL;
    float2 tex : TEXCOORD0;
};

VSOutput main(VSInput input){
    VSOutput result;

    float4 worldPos = mul(world, float4(input.position, 1.0));

    float4 viewPos = mul(view, worldPos);
    result.position = mul(projection, viewPos);
    result.tex = input.tex;
    result.normal = float4(input.normal, 1.0);


    return result;
}