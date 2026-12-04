#include "Common.hlsli"

Texture2D tex0 : register(t0);

SamplerState smp0 : register(s0);


float4 BasicPS(BasicType input) : SV_TARGET
{
	return tex0.Sample(smp0, input.uv);
}

float4 UIPS(BasicType input) : SV_TARGET
{
	return tex0.Sample(smp0, input.uv);
}

float4 PlayerPS(OutputPlayer input) : SV_TARGET
{
    float3 light = normalize(float3(1.0f, -1.0f, 1.0f));
    float3 brightness = dot(-light, input.normal.xyz);
	return float4(brightness, 1.0f);
}


float4 ModelPS(OutputModel input) : SV_TARGET
{
    return float4(input.uv, 0.0f, 1.0f);
}

