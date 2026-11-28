#version 330 core
// 合成：光照缓冲（各光源加法混合的结果）+ G-Buffer 里的反射率做环境光，再转回显示空间
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D lightingTexture;
uniform sampler2D gAlbedoSpec;
uniform float ambientStrength;
uniform bool gammaCorrect;

void main()
{
    vec3 lighting = texture(lightingTexture, TexCoords).rgb;
    vec3 albedo = texture(gAlbedoSpec, TexCoords).rgb;

    vec3 color = albedo * ambientStrength + lighting;
    if (gammaCorrect)
        color = pow(color, vec3(1.0 / 2.2));

    FragColor = vec4(color, 1.0);
}
