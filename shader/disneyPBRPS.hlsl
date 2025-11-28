#include "common.hlsl"

//—— 贴图和采样器 ——
Texture2D    _AlbedoMap     : register(t0);
SamplerState _AlbedoSampler : register(s0);

Texture2D    _NormalMap      : register(t1);  
SamplerState _NormalSampler  : register(s1); 

//—— 简易 GGX/PBR 辅助函数 ——
static const float PI = 3.14159265359;

float  DistributionGGX    (float3 N, float3 H, float roughness);
float  GeometrySchlickGGX(float NdotV,   float roughness);
float  GeometrySmith     (float3 N, float3 V, float3 L, float roughness);
float3 FresnelSchlick    (float cosTheta, float3 F0);

void main(in PS_IN In, out float4 outDiffuse : SV_Target)
{
    // 1) Albedo 与 顶点色
    float3 albedo;
    
    if (Material.TextureEnable)
    {
        albedo = _AlbedoMap.Sample(_AlbedoSampler, In.TexCoord);
        albedo *= In.Diffuse;
    }
    else
    {
        albedo = In.Diffuse;
    }


    // 2) 参数
    float  metallic  = saturate(Parameter.x);
    float  roughness = max(Parameter.y, 0.05);
    float  ao        = saturate(Parameter.z);

    // 3) 各向量
    float3 N = normalize(In.Normal.xyz);
    float3 V = normalize(CameraPosition.xyz - In.WorldPosition.xyz);
    float3 L = normalize(Light.Position.xyz   - In.WorldPosition.xyz);
    float3 H = normalize(V + L);

    // 4) 点积
    float NdotL = max(dot(N, L), 0.0);
    float NdotV = max(dot(N, V), 0.0);
    float VdotH = max(dot(V, H), 0.0);

    // 5) 基底反射率 F0
    float3 F0 = lerp(float3(0.04, 0.04, 0.04), albedo, metallic);

    // 6) Cook–Torrance
    float  D = DistributionGGX(N, H, roughness);
    float  G = GeometrySmith(N, V, L, roughness);
    float3 F = FresnelSchlick(VdotH, F0);
    float3 specular = (D * G * F) / max(4.0 * NdotV * NdotL, 1e-6);

    // 7) 漫反射 vs 镜面反射份额
    float3 kS      = F;
    float3 kD      = (1.0 - kS) * (1.0 - metallic);
    float3 diffuse = kD * albedo / PI;

    // 计算法线与地面法向的点积，区分朝上/朝下
    float NdotUp = saturate(dot(N, Light.GroundNormal.rgb));  
    // 插值出上半球(天空)和下半球(地面)的环境光
    float3 hemiColor = lerp(Light.GroundColor.rgb, Light.SkyColor.rgb, NdotUp);
    // 把半球光叠加到漫反射上
    float3 ambient = hemiColor * albedo * ao;
    
    // 在 Specular 之后、环境光之前，或直接叠加到 color 上
    float rimPower     = 1.0;                              // 控制边缘高光宽窄
    float rimIntensity = 0.3;                              // 控制强度
    float rimFactor    = pow(saturate(1.0 - dot(N, V)), rimPower);
    float3 rimColor   = float3(0.9, 0.8, 1.0);            // 可以改成你想要的边缘色

    float3 rimLight   = rimColor * rimFactor * rimIntensity;

    // 把它加到最终颜色上
    float3 color = (ambient 
                 + (diffuse + specular) * Light.Diffuse.rgb * NdotL
                 + rimLight);
    outDiffuse = float4(color, In.Diffuse.a);
}

float DistributionGGX(float3 N, float3 H, float roughness)
{
    float a   = roughness*roughness;
    float a2  = a*a;
    float NdotH = max(dot(N,H), 0.0);
    float denom = NdotH*NdotH*(a2 - 1) + 1;
    return a2 / (PI * denom*denom);
}

float GeometrySchlickGGX(float NdotV, float roughness)
{
    float r = roughness + 1.0;
    float k = (r*r) / 8.0;
    return NdotV / (NdotV*(1.0 - k) + k);
}

float GeometrySmith(float3 N, float3 V, float3 L, float roughness)
{
    float NdotV = max(dot(N,V),0.0);
    float NdotL = max(dot(N,L),0.0);
    return GeometrySchlickGGX(NdotV, roughness)
         * GeometrySchlickGGX(NdotL, roughness);
}

float3 FresnelSchlick(float cosTheta, float3 F0)
{
    return F0 + (1.0 - F0) * pow(1.0 - cosTheta, 5.0);
}
