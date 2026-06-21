#include "Common.hlsli"

struct VSInput {
    float3 pos : POSITION;
    float4 color : COLOR;
    float3 normal : NORMAL;
    float2 texCoord : TEXCOORD0;
    uint texID : TEXCOORD1;
};

struct VSOutput {
    float4 position : SV_POSITION;
    float4 color : COLOR0;
    float3 normal : NORMAL0;
    float3 fragPos : TEXCOORD0;
    float2 fragUV : TEXCOORD1;

    nointerpolation uint fragTexID : TEXCOORD2;
};

VSOutput main(VSInput input) {
    VSOutput output;

    float4 worldPos = mul(world, float4(input.pos, 1.0));

    output.fragPos = worldPos.xyz;
    output.fragUV = input.texCoord;
    output.fragTexID = input.texID;

    float4 viewPos = mul(view, worldPos);
    float4 projectionPos = mul(projection, viewPos);

    output.position = projectionPos;

    output.color = input.color;

    //output.position = float4(input.pos, 1.0);

    return output;
}
