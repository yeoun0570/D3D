
sampler g_LinearSampler : register(s0);
sampler g_PointSampler : register(s1);

cbuffer LightBuffer : register(b0)
{
    float4 g_vLightDir;
    float4 g_vLightPos;
    float4 g_vLightRange;

    float4 g_vLightDiffuse;
    float4 g_vLightAmbient;
    float4 g_vLightSpecular;
};