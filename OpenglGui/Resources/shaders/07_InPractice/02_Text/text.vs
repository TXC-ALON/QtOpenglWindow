#version 330 core
layout (location = 0) in vec2 aPos;      // 屏幕像素坐标，左上角为原点
layout (location = 1) in vec2 aTexCoord;

uniform vec2 viewport;

out vec2 vTexCoord;

void main()
{
    vec2 ndc = vec2(aPos.x / viewport.x * 2.0 - 1.0,
                    1.0 - aPos.y / viewport.y * 2.0);
    gl_Position = vec4(ndc, 0.0, 1.0);
    vTexCoord = aTexCoord;
}
