#version 330 core
in vec3 vNormal;
in vec3 vFragPos;
out vec4 FragColor;

uniform vec3 objectColor;
uniform vec3 lightDir;
uniform vec3 lightColor;

void main()
{
    vec3 N = normalize(vNormal);
    float diff = max(dot(N, normalize(-lightDir)), 0.0);

    vec3 ambient = 0.22 * objectColor;
    vec3 diffuse = diff * lightColor * objectColor;
    FragColor = vec4(ambient + diffuse, 1.0);
}
