#version 330 core
in vec3 vNormal;
in vec3 vColor;
in vec3 vWorldPos;

out vec4 FragColor;

uniform vec3 lightDir;
uniform vec3 camPos;

void main()
{
    vec3 N = normalize(vNormal);
    vec3 L = normalize(-lightDir);

    float diff = max(dot(N, L), 0.0);

    vec3 V = normalize(camPos - vWorldPos);
    vec3 H = normalize(L + V);
    float spec = pow(max(dot(N, H), 0.0), 48.0) * 0.35;

    vec3 color = vColor * (0.16 + 0.9 * diff) + vec3(spec);

    // 和前面几章一致，最后做一次 gamma 校正
    FragColor = vec4(pow(color, vec3(1.0 / 2.2)), 1.0);
}
