// PBRVS.hlsl
#include "common.hlsl"

void main(in VS_IN In, out PS_IN Out)
{
    // 变换到裁剪空间
    matrix wvp = mul(mul(World, View), Projection);
    Out.Position     = mul(In.Position, wvp);

    // 世界空间法线
    float4 normal     = float4(In.Normal.xyz, 0.0);
    float4 worldNormal = mul(normal, World);
    Out.Normal        = normalize(worldNormal);

    // 顶点色、UV、世界空间位置传递
    Out.Diffuse       = In.Diffuse;
    Out.TexCoord      = In.TexCoord;
    Out.WorldPosition = mul(In.Position, World);

}   