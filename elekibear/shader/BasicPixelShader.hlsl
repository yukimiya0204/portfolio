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


float4 ModelPS(OutputModel input) : SV_TARGET
{
    return tex0.Sample(smp0, input.uv);
}

float4 Color2DPS(OutputColor2D input) : SV_TARGET
{
    return input.color;
}

