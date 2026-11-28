#version 330 core
// 逐物体版：模型矩阵走 uniform，每个立方体提交一次 drawcall
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;
uniform vec3 objectColor;

out vec3 vNormal;
out vec3 vColor;
out vec3 vWorldPos;

void main()
{
    vec4 world = model * vec4(aPos, 1.0);
    vWorldPos = world.xyz;
    vNormal = mat3(model) * aNormal;
    vColor = objectColor;

    gl_Position = projection * view * world;
}
