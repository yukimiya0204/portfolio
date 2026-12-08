struct BasicType
{
    float4 pos : SV_POSITION;
    float2 uv : TEXCOORD0;
};

struct OutputPlayer
{
    float4 pos : SV_POSITION;
    float4 normal : NORMAL;
    float2 uv : TEXCOORD0;
};

struct OutputModel
{
    float4 svpos : SV_POSITION;
    float4 color : COLOR;
    float2 uv : TEXCOORD0;
};
