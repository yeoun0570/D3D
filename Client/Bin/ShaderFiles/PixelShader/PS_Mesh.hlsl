
#include "../../../../EngineSDK/hlsl/Engine_PixelShader_Defines.hlsli"

texture2D g_DiffuseTexture[1] : register(t0);



struct Pixel_In
{
    float4 vPosition : SV_POSITION;
    float4 vNormal : NORMAL;
    float2 vTexcoord : TEXCOORD0;
    float4 vWorldPos : TEXCOORD1;
};

struct Pixel_Out
{
    float4 vColor : SV_TARGET0; 
};

Pixel_Out main(Pixel_In In)
{
    Pixel_Out Out;
    
    vector  vMtrlDiffuse = g_DiffuseTexture[0].Sample(g_LinearSampler, In.vTexcoord);
    if (vMtrlDiffuse.a < 0.3f)
        discard;
    
    float fShade = max(dot(normalize(g_vLightDir) * -1.f, In.vNormal), 0.f);
    
    
    vector vLook = In.vWorldPos - g_vCamPosition;
    vector vReflect = reflect(normalize(g_vLightDir), In.vNormal);
    
    float fSpecular = pow(max(dot(normalize(vLook) * -1.f, normalize(vReflect)), 0.f), 50.f);
    
    
    Out.vColor = g_vLightDiffuse * vMtrlDiffuse * saturate(fShade + (g_vLightAmbient * g_vMtrlAmbient)) 
        + (g_vLightSpecular * g_vMtrlSpecular) * fSpecular;
    
    return Out;
}

Pixel_Out main_alpha(Pixel_In In)
{
    Pixel_Out Out;
    
    vector vMtrlDiffuse = g_DiffuseTexture[0].Sample(g_LinearSampler, In.vTexcoord);
    if (vMtrlDiffuse.a < 0.3f)
        discard;
    
    float fShade = max(dot(normalize(g_vLightDir) * -1.f, In.vNormal), 0.f);
    
    
    vector vLook = In.vWorldPos - g_vCamPosition;
    vector vReflect = reflect(normalize(g_vLightDir), In.vNormal);
    
    float fSpecular = pow(max(dot(normalize(vLook) * -1.f, normalize(vReflect)), 0.f), 50.f);
    
    
    Out.vColor = g_vLightDiffuse * vMtrlDiffuse * saturate(fShade + (g_vLightAmbient * g_vMtrlAmbient))
        + (g_vLightSpecular * g_vMtrlSpecular) * fSpecular;
    
    Out.vColor.gb = 0.f;
    Out.vColor.a = 0.3f;
    
    return Out;
}