#ifndef GEOMETRYUTIL_H
#define GEOMETRYUTIL_H

#include <vector>
#include <cmath>
#include <QVector3D>
#include <QVector2D>

// 几何生成工具：所有数据均为交错布局的 float 数组，直接喂给 VBO
// 这里不依赖 QOpenGLBuffer，纯粹产生顶点数据，方便各示例复用
namespace GeometryUtil
{

// 生成 UV 球体
// 交错格式：position(3) + normal(3) + texCoord(2) = 8 floats/vertex
inline std::vector<float> createSphere(float radius = 0.5f, int sectorCount = 64, int stackCount = 32)
{
    std::vector<float> data;
    if (sectorCount < 3)
        sectorCount = 3;
    if (stackCount < 2)
        stackCount = 2;
    data.reserve(static_cast<size_t>(sectorCount) * stackCount * 6 * 8);

    auto push = [&data](const QVector3D &pos, const QVector3D &normal, float u, float v) {
        data.push_back(pos.x());
        data.push_back(pos.y());
        data.push_back(pos.z());
        data.push_back(normal.x());
        data.push_back(normal.y());
        data.push_back(normal.z());
        data.push_back(u);
        data.push_back(v);
    };

    const float PI = 3.14159265359f;
    for (int i = 0; i < stackCount; ++i)
    {
        const float phi1 = PI * static_cast<float>(i) / stackCount;
        const float phi2 = PI * static_cast<float>(i + 1) / stackCount;
        const float vt1 = 1.0f - static_cast<float>(i) / stackCount;
        const float vt2 = 1.0f - static_cast<float>(i + 1) / stackCount;

        for (int j = 0; j < sectorCount; ++j)
        {
            const float theta1 = 2.0f * PI * static_cast<float>(j) / sectorCount;
            const float theta2 = 2.0f * PI * static_cast<float>(j + 1) / sectorCount;
            const float u1 = static_cast<float>(j) / sectorCount;
            const float u2 = static_cast<float>(j + 1) / sectorCount;

            auto unit = [](float phi, float theta) {
                return QVector3D(std::sin(phi) * std::cos(theta),
                                 std::cos(phi),
                                 std::sin(phi) * std::sin(theta));
            };

            const QVector3D n1 = unit(phi1, theta1);
            const QVector3D n2 = unit(phi1, theta2);
            const QVector3D n3 = unit(phi2, theta1);
            const QVector3D n4 = unit(phi2, theta2);

            const QVector3D v1 = n1 * radius;
            const QVector3D v2 = n2 * radius;
            const QVector3D v3 = n3 * radius;
            const QVector3D v4 = n4 * radius;

            // 逆时针绕序，保证从球外看是正面
            push(v1, n1, u1, vt1);
            push(v4, n4, u2, vt2);
            push(v3, n3, u1, vt2);

            push(v1, n1, u1, vt1);
            push(v2, n2, u2, vt1);
            push(v4, n4, u2, vt2);
        }
    }
    return data;
}

// 天空盒立方体：只需要 position(3)，36 个顶点
inline std::vector<float> createSkyboxCube()
{
    return {
        -1.0f, 1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,
        1.0f, 1.0f, -1.0f,
        -1.0f, 1.0f, -1.0f,

        -1.0f, -1.0f, 1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f, 1.0f, -1.0f,
        -1.0f, 1.0f, -1.0f,
        -1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, 1.0f,

        1.0f, -1.0f, -1.0f,
        1.0f, -1.0f, 1.0f,
        1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,

        -1.0f, -1.0f, 1.0f,
        -1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f,
        1.0f, -1.0f, 1.0f,
        -1.0f, -1.0f, 1.0f,

        -1.0f, 1.0f, -1.0f,
        1.0f, 1.0f, -1.0f,
        1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f,
        -1.0f, 1.0f, 1.0f,
        -1.0f, 1.0f, -1.0f,

        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f, 1.0f,
        1.0f, -1.0f, -1.0f,
        1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f, 1.0f,
        1.0f, -1.0f, 1.0f};
}

// 普通立方体：position(3) + normal(3)，36 个顶点，面朝外（CCW）
inline std::vector<float> createCube(float size = 1.0f)
{
    const float s = size * 0.5f;
    const float faces[6][3] = {
        {1.0f, 0.0f, 0.0f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f},
        {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, -1.0f}};

    // 每个面的四个角，按从面外侧看逆时针排列
    const float corners[6][4][3] = {
        {{s, -s, s}, {s, -s, -s}, {s, s, -s}, {s, s, s}},       // +X
        {{-s, -s, -s}, {-s, -s, s}, {-s, s, s}, {-s, s, -s}},   // -X
        {{-s, s, s}, {s, s, s}, {s, s, -s}, {-s, s, -s}},       // +Y
        {{-s, -s, -s}, {s, -s, -s}, {s, -s, s}, {-s, -s, s}},   // -Y
        {{-s, -s, s}, {s, -s, s}, {s, s, s}, {-s, s, s}},       // +Z
        {{s, -s, -s}, {-s, -s, -s}, {-s, s, -s}, {s, s, -s}}};  // -Z

    std::vector<float> data;
    data.reserve(36 * 6);
    for (int f = 0; f < 6; ++f)
    {
        const int order[6] = {0, 1, 2, 0, 2, 3};
        for (int i = 0; i < 6; ++i)
        {
            const float *p = corners[f][order[i]];
            data.push_back(p[0]);
            data.push_back(p[1]);
            data.push_back(p[2]);
            data.push_back(faces[f][0]);
            data.push_back(faces[f][1]);
            data.push_back(faces[f][2]);
        }
    }
    return data;
}

// 带 UV 的立方体：position(3) + normal(3) + texCoord(2)，36 个顶点，面朝外（CCW）
inline std::vector<float> createCubeUV(float size = 1.0f)
{
    const float s = size * 0.5f;
    const float faces[6][3] = {
        {1.0f, 0.0f, 0.0f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f},
        {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, -1.0f}};

    const float corners[6][4][3] = {
        {{s, -s, s}, {s, -s, -s}, {s, s, -s}, {s, s, s}},       // +X
        {{-s, -s, -s}, {-s, -s, s}, {-s, s, s}, {-s, s, -s}},   // -X
        {{-s, s, s}, {s, s, s}, {s, s, -s}, {-s, s, -s}},       // +Y
        {{-s, -s, -s}, {s, -s, -s}, {s, -s, s}, {-s, -s, s}},   // -Y
        {{-s, -s, s}, {s, -s, s}, {s, s, s}, {-s, s, s}},       // +Z
        {{s, -s, -s}, {-s, -s, -s}, {-s, s, -s}, {s, s, -s}}};  // -Z

    const float uvs[4][2] = {{0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f}};

    std::vector<float> data;
    data.reserve(36 * 8);
    for (int f = 0; f < 6; ++f)
    {
        const int order[6] = {0, 1, 2, 0, 2, 3};
        for (int i = 0; i < 6; ++i)
        {
            const int corner = order[i];
            const float *p = corners[f][corner];
            data.push_back(p[0]);
            data.push_back(p[1]);
            data.push_back(p[2]);
            data.push_back(faces[f][0]);
            data.push_back(faces[f][1]);
            data.push_back(faces[f][2]);
            data.push_back(uvs[corner][0]);
            data.push_back(uvs[corner][1]);
        }
    }
    return data;
}

// 全屏四边形（用于 BRDF LUT）：position(3) + texCoord(2)
inline std::vector<float> createFullscreenQuad()
{
    return {
        // positions        // texCoords
        -1.0f, 1.0f, 0.0f, 0.0f, 1.0f,
        -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
        1.0f, 1.0f, 0.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 0.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
        1.0f, -1.0f, 0.0f, 1.0f, 0.0f};
}

} // namespace GeometryUtil

#endif // GEOMETRYUTIL_H
