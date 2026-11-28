#version 330 core
// 最终光照：环境光乘以 SSAO 结果，点光源照常叠加
out vec4 FragColor;

in vec2 TexCoords;

const int MAX_LIGHTS = 4;

uniform sampler2D gPosition;
uniform sampler2D gNormal;
uniform sampler2D gAlbedo;
uniform sampler2D ssao;

uniform vec3 lightPositions[MAX_LIGHTS];
uniform vec3 lightColors[MAX_LIGHTS];
uniform int lightCount;

uniform vec3 viewPos;
uniform float ambientStrength;
uniform float intensity;
uniform float aoStrength;
uniform bool showAO;
uniform bool gammaCorrect;

void main()
{
    vec3 FragPos = texture(gPosition, TexCoords).rgb;
    vec3 Normal = normalize(texture(gNormal, TexCoords).rgb);
    vec3 albedo = texture(gAlbedo, TexCoords).rgb;
    float ao = texture(ssao, TexCoords).r;

    if (showAO)
    {
        FragColor = vec4(vec3(ao), 1.0);
        return;
    }

    float occlusion = mix(1.0, ao, aoStrength);

    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 color = albedo * ambientStrength * occlusion;

    for (int i = 0; i < MAX_LIGHTS; ++i)
    {
        if (i >= lightCount)
            break;

        vec3 lightDir = normalize(lightPositions[i] - FragPos);
        float diff = max(dot(Normal, lightDir), 0.0);

        vec3 halfway = normalize(lightDir + viewDir);
        float spec = pow(max(dot(Normal, halfway), 0.0), 64.0) * 0.35;

        float distance = length(lightPositions[i] - FragPos);
        float attenuation = 1.0 / (distance * distance);

        color += (albedo * diff + vec3(spec)) * lightColors[i] * attenuation * intensity;
    }

    if (gammaCorrect)
        color = pow(color, vec3(1.0 / 2.2));

    FragColor = vec4(color, 1.0);
}
