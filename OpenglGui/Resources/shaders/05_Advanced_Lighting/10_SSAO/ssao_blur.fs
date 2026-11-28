#version 330 core
// 4x4 均值模糊：SSAO 是按像素独立采样的，直接叠加会有明显噪点
out float FragColor;

in vec2 TexCoords;

uniform sampler2D ssaoInput;
uniform vec2 texelSize;

void main()
{
    float result = 0.0;
    for (int x = -2; x < 2; ++x)
    {
        for (int y = -2; y < 2; ++y)
        {
            vec2 offset = vec2(float(x), float(y)) * texelSize;
            result += texture(ssaoInput, TexCoords + offset).r;
        }
    }
    FragColor = result / 16.0;
}
