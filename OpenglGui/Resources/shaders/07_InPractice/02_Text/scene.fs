#version 330 core
in vec3 vNormal;
in vec2 vTexCoord;
in vec3 vFragPos;
out vec4 FragColor;

uniform sampler2D marbleTexture;
uniform vec3 lightDir;

void main()
{
    vec3 albedo = texture(marbleTexture, vTexCoord).rgb;
    vec3 N = normalize(vNormal);

    float diff = max(dot(N, normalize(-lightDir)), 0.0);
    vec3 ambient = 0.30 * albedo;
    vec3 diffuse = diff * albedo * vec3(1.0, 0.97, 0.92) * 1.9;

    // 一点边缘压暗，让球体轮廓更清楚
    float rim = pow(1.0 - max(dot(N, normalize(vec3(0.0, 0.0, 1.0))), 0.0), 3.0);

    FragColor = vec4((ambient + diffuse) * (1.0 - 0.35 * rim), 1.0);
}
