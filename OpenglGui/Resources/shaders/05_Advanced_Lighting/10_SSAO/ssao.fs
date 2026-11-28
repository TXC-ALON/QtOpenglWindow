#version 330 core
// SSAO：沿像素法线的半球内撒采样点，看有多少点被邻近几何挡在“更靠近相机”的位置，
// 遮挡越多说明这里越凹，环境光应该越暗。
out float FragColor;

in vec2 TexCoords;

const int MAX_KERNEL = 64;

uniform sampler2D gPosition;
uniform sampler2D gNormal;
uniform sampler2D texNoise;

uniform vec3 samples[MAX_KERNEL];
uniform mat4 viewProj;
uniform vec3 cameraPos;

uniform int kernelSize;
uniform float radius;
uniform float bias;
uniform vec2 noiseScale;

void main()
{
    vec3 fragPos = texture(gPosition, TexCoords).rgb;

    // 背景（没有几何）直接当作完全不遮挡
    if (dot(fragPos, fragPos) < 1e-6)
    {
        FragColor = 1.0;
        return;
    }

    vec3 normal = normalize(texture(gNormal, TexCoords).rgb);
    vec3 randomVec = normalize(texture(texNoise, TexCoords * noiseScale).xyz);

    // 用随机向量构造切线空间，让采样核绕法线随机旋转，避免出现规则条纹
    vec3 tangent = normalize(randomVec - normal * dot(randomVec, normal));
    vec3 bitangent = cross(normal, tangent);
    mat3 TBN = mat3(tangent, bitangent, normal);

    float fragDist = length(fragPos - cameraPos);
    float occlusion = 0.0;

    for (int i = 0; i < MAX_KERNEL; ++i)
    {
        if (i >= kernelSize)
            break;

        // 半球内的采样点（世界坐标）
        vec3 samplePos = fragPos + (TBN * samples[i]) * radius;

        // 投影到屏幕，看这个方向上真正的场景表面有多远
        vec4 offset = viewProj * vec4(samplePos, 1.0);
        if (offset.w <= 0.0)
            continue;
        vec3 ndc = offset.xyz / offset.w;
        ndc = ndc * 0.5 + 0.5;
        if (ndc.x < 0.0 || ndc.x > 1.0 || ndc.y < 0.0 || ndc.y > 1.0)
            continue;

        vec3 scenePos = texture(gPosition, ndc.xy).rgb;
        if (dot(scenePos, scenePos) < 1e-6)
            continue; // 该方向是天空

        float sceneDist = length(scenePos - cameraPos);
        float sampleDist = length(samplePos - cameraPos);

        // 场景表面比采样点更靠近相机 -> 采样点被挡住
        float blocked = step(sceneDist, sampleDist - bias);
        // 距离太远的遮挡物不算（否则远处墙面会把近处全弄脏）
        float rangeCheck = smoothstep(0.0, 1.0, radius / max(abs(fragDist - sceneDist), 1e-4));

        occlusion += blocked * rangeCheck;
    }

    occlusion = 1.0 - (occlusion / float(kernelSize));
    FragColor = clamp(occlusion, 0.0, 1.0);
}
