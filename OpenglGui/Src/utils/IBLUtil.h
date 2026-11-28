#ifndef IBLUTIL_H
#define IBLUTIL_H

#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLBuffer>
#include <QMatrix4x4>
#include <QStringList>

#include <memory>

class ShaderUtil;

// IBL 相关的离屏预计算工具
// 负责：环境立方体贴图创建、辐照度卷积、预过滤环境贴图、BRDF LUT、天空盒绘制
class IBLUtil
{
public:
    IBLUtil(QOpenGLFunctions_3_3_Core *gl, const QString &skyboxVs, const QString &skyboxFs);
    ~IBLUtil();

    // 天空盒六个面（+X, +Y, +Z, -X, -Y, -Z），顺序与 cubemap 约定一致
    static QStringList skyboxFaces();

    // 用六张图片直接生成环境立方体贴图，返回纹理 id
    unsigned int createEnvironmentCubemap(const QStringList &faces, int *outSize = nullptr);

    // 漫反射辐照度贴图（32x32 足够，低频信息）
    unsigned int createIrradianceMap(unsigned int envCubemap, const QString &vs, const QString &fs, int size = 32);

    // 预过滤环境贴图（带 mipmap，各级对应不同粗糙度）
    unsigned int createPrefilterMap(unsigned int envCubemap, const QString &vs, const QString &fs,
                                    int size = 128, int mipLevels = 5, int sampleCount = 256,
                                    int envResolution = 512);

    // BRDF 积分查找表
    unsigned int createBRDFLUT(const QString &vs, const QString &fs, int size = 512);

    // 绘制天空盒（内部会临时关闭深度写入与面剔除）
    void renderSkybox(unsigned int cubemap, const QMatrix4x4 &projection, const QMatrix4x4 &view);

private:
    unsigned int createEmptyCubemap(int size, int mipLevels);
    void renderCube();
    void renderQuad();
    void initCubeBuffers();

private:
    QOpenGLFunctions_3_3_Core *m_gl = nullptr;

    QOpenGLVertexArrayObject m_cubeVAO;
    QOpenGLBuffer m_cubeVBO;
    QOpenGLVertexArrayObject m_quadVAO;
    QOpenGLBuffer m_quadVBO;

    std::unique_ptr<ShaderUtil> m_skyboxShader;
};

#endif // IBLUTIL_H
