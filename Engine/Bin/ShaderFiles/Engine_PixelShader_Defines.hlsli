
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


cbuffer Freq_Frame : register(b1)
{
    row_major float4x4 g_OrthoViewMatrix, g_OrthoProjMatrix;
    row_major float4x4 g_OrthoViewMatrixInv, g_OrthoProjMatrixInv;
    row_major float4x4 g_ViewMatrix, g_ProjMatrix;
    row_major float4x4 g_ViewMatrixInv, g_ProjMatrixInv;
    float4 g_vCamPosition;
};

static const vector g_vMtrlAmbient = 1.f;
static const vector g_vMtrlSpecular = 1.f;
