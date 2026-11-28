#version 330 core
in vec2 vTexCoord;
out vec4 FragColor;

uniform sampler2D glyphAtlas;
uniform vec3 textColor;

void main()
{
    // 图集里画的是白色字形，取红色通道当透明度即可
    float alpha = texture(glyphAtlas, vTexCoord).r;
    if (alpha < 0.003)
        discard;

    FragColor = vec4(textColor, alpha);
}
