#include "Common.hlsli"

#define MAX_BONES 512

cbuffer screenSize : register(b0)
{
    float screenW;
    float screenH;
};

cbuffer worldMatrix : register(b1)
{
    matrix world;
};  

cbuffer SceneData : register(b2)
{
    matrix view;
    matrix proj;
    float3 eye;
};	

cbuffer SkinningPallete : register(b3)
{
    matrix bones[MAX_BONES];
};

BasicType BasicVS(
float4 pos : POSITION, 
float2 uv : TEXCOORD0
)
{
    BasicType output;
	pos = mul(world, pos);
    output.pos = mul(proj, mul(view, pos));
	output.uv = uv;
	return output;
}


BasicType UIVS(
float4 pos : POSITION,
float2 uv : TEXCOORD
)
{
    BasicType output;
    output.pos.x = (pos.x / screenW) * 2.0f - 1.0f;
    output.pos.y = (pos.y / screenH) * (-2.0f) + 1.0f;
    output.pos.z = pos.z;
    output.pos.w = 1.0f;
    output.uv = uv;
    return output;
}

OutputModel ModelVS(
float4 pos : POSITION,
float4 normal : NORMAL,
float2 uv : TEXCOORD0,
float3 tangent : TANGENT,
float4 color : COLOR,
uint4 boneIndeices : BONE_INDICES,
float4 boneWeights : BONE_WEIGHTS
)
{
    OutputModel output;
    float4 skinnedPos = 
          mul(bones[boneIndeices.x], pos) * boneWeights.x
        + mul(bones[boneIndeices.y], pos) * boneWeights.y
        + mul(bones[boneIndeices.z], pos) * boneWeights.z
        + mul(bones[boneIndeices.w], pos) * boneWeights.w;
    
    float4 worldPos = mul(world, skinnedPos);
    output.svpos = mul(proj, mul(view, worldPos));
    
    output.color = color;
    output.uv = uv;
    
    return output;
}


OutputColor2D Color2DVS(
float4 pos : POSITION,
float2 uv : TEXCOORD0,
float4 color : COLOR
)
{
    OutputColor2D output;
    output.pos.x = (pos.x / screenW) * 2.0f - 1.0f;
    output.pos.y = (pos.y / screenH) * (-2.0f) + 1.0f;
    output.pos.z = pos.z;
    output.pos.w = 1.0f;
    output.uv = uv;
    output.color = color;
    return output;
}

