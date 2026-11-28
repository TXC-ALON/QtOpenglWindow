#version 330 core
// 几何 pass：一次渲染把世界坐标 / 法线 / 反射率+高光写进三张 G-Buffer
layout (location = 0) out vec3 gPosition;
layout (location = 1) out vec3 gNormal;
layout (location = 2) out vec4 gAlbedoSpec;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

uniform sampler2D diffuseTexture;
uniform float specularStrength;

void main()
{
    gPosition = FragPos;
    gNormal = normalize(Normal);
    gAlbedoSpec.rgb = texture(diffuseTexture, TexCoords).rgb;
    gAlbedoSpec.a = specularStrength;
}
