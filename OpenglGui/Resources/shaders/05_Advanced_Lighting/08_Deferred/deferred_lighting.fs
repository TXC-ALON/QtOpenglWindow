#version 330 core
// 光照 pass：从 G-Buffer 取回几何信息，逐光源做 Blinn-Phong。
// 与正向渲染的区别在于：这里只有屏幕上的像素，几何复杂度与光源数量彻底解耦。
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D gPosition;
uniform sampler2D gNormal;
uniform sampler2D gAlbedoSpec;

const int MAX_LIGHTS = 32;
uniform vec3 lightPositions[MAX_LIGHTS];
uniform vec3 lightColors[MAX_LIGHTS];
uniform int lightCount;

uniform vec3 viewPos;
uniform float intensity;
uniform float ambientStrength;
uniform bool gammaCorrect;

void main()
{
    vec3 FragPos = texture(gPosition, TexCoords).rgb;
    vec3 Normal = normalize(texture(gNormal, TexCoords).rgb);
    vec4 albedoSpec = texture(gAlbedoSpec, TexCoords);
    vec3 albedo = albedoSpec.rgb;

    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 lighting = vec3(0.0);

    for (int i = 0; i < MAX_LIGHTS; ++i)
    {
        if (i >= lightCount)
            break;

        vec3 lightDir = normalize(lightPositions[i] - FragPos);
        // 漫反射
        float diff = max(dot(Normal, lightDir), 0.0);
        // 高光（Blinn-Phong 半程向量）
        vec3 halfway = normalize(lightDir + viewDir);
        float spec = pow(max(dot(Normal, halfway), 0.0), 64.0) * albedoSpec.a;
        // 衰减
        float distance = length(lightPositions[i] - FragPos);
        float attenuation = 1.0 / (distance * distance);

        vec3 radiance = lightColors[i] * attenuation * intensity;
        lighting += (albedo * diff + vec3(spec)) * radiance;
    }

    vec3 color = albedo * ambientStrength + lighting;
    if (gammaCorrect)
        color = pow(color, vec3(1.0 / 2.2));

    FragColor = vec4(color, 1.0);
}
