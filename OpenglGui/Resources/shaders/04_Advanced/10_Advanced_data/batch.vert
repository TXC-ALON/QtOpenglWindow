#version 330 core
// 批处理版：模型矩阵来自实例属性（attribute divisor = 1），一次 drawArraysInstanced 画完
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
// mat4 占 4 个 location：2,3,4,5
layout (location = 2) in mat4 aInstanceMatrix;
layout (location = 6) in vec3 aInstanceColor;

uniform mat4 projection;
uniform mat4 view;

out vec3 vNormal;
out vec3 vColor;
out vec3 vWorldPos;

void main()
{
    vec4 world = aInstanceMatrix * vec4(aPos, 1.0);
    vWorldPos = world.xyz;
    vNormal = mat3(aInstanceMatrix) * aNormal; // 只做均匀缩放，取 3x3 即可
    vColor = aInstanceColor;

    gl_Position = projection * view * world;
}
