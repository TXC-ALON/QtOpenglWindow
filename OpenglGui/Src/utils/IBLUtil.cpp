#include "IBLUtil.h"
#include "ShaderUtil.h"
#include "GeometryUtil.h"

#include <QImage>
#include <QDebug>
#include <algorithm>
#include <vector>

namespace
{
QMatrix4x4 lookAtDir(const QVector3D &dir, const QVector3D &up)
{
    QMatrix4x4 m;
    m.lookAt(QVector3D(0.0f, 0.0f, 0.0f), dir, up);
    return m;
}
} // namespace

IBLUtil::IBLUtil(QOpenGLFunctions_3_3_Core *gl, const QString &skyboxVs, const QString &skyboxFs)
    : m_gl(gl)
{
    // 立方体六个面之间做无缝过滤
    m_gl->glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);

    m_skyboxShader = std::make_unique<ShaderUtil>(skyboxVs, skyboxFs);

    initCubeBuffers();
}

IBLUtil::~IBLUtil()
{
    m_cubeVBO.destroy();
    m_cubeVAO.destroy();
    m_quadVBO.destroy();
    m_quadVAO.destroy();
}

QStringList IBLUtil::skyboxFaces()
{
    return QStringList{
        ":/Resources/textures/skybox/right.jpg",
        ":/Resources/textures/skybox/top.jpg",
        ":/Resources/textures/skybox/front.jpg",
        ":/Resources/textures/skybox/left.jpg",
        ":/Resources/textures/skybox/bottom.jpg",
        ":/Resources/textures/skybox/back.jpg"};
}

void IBLUtil::initCubeBuffers()
{
    {
        std::vector<float> vertices = GeometryUtil::createSkyboxCube();
        m_cubeVAO.create();
        m_cubeVAO.bind();
        m_cubeVBO.create();
        m_cubeVBO.bind();
        m_cubeVBO.allocate(vertices.data(), static_cast<int>(vertices.size() * sizeof(float)));
        m_gl->glEnableVertexAttribArray(0);
        m_gl->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
        m_cubeVAO.release();
    }
    {
        std::vector<float> vertices = GeometryUtil::createFullscreenQuad();
        m_quadVAO.create();
        m_quadVAO.bind();
        m_quadVBO.create();
        m_quadVBO.bind();
        m_quadVBO.allocate(vertices.data(), static_cast<int>(vertices.size() * sizeof(float)));
        m_gl->glEnableVertexAttribArray(0);
        m_gl->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), nullptr);
        m_gl->glEnableVertexAttribArray(1);
        m_gl->glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), reinterpret_cast<void *>(3 * sizeof(float)));
        m_quadVAO.release();
    }
}

void IBLUtil::renderCube()
{
    m_cubeVAO.bind();
    m_gl->glDrawArrays(GL_TRIANGLES, 0, 36);
    m_cubeVAO.release();
}

void IBLUtil::renderQuad()
{
    m_quadVAO.bind();
    m_gl->glDrawArrays(GL_TRIANGLES, 0, 6);
    m_quadVAO.release();
}

unsigned int IBLUtil::createEmptyCubemap(int size, int mipLevels)
{
    unsigned int tex = 0;
    m_gl->glGenTextures(1, &tex);
    m_gl->glBindTexture(GL_TEXTURE_CUBE_MAP, tex);

    const int levels = std::max(1, mipLevels);
    for (int level = 0; level < levels; ++level)
    {
        const int levelSize = std::max(1, size >> level);
        for (int face = 0; face < 6; ++face)
        {
            m_gl->glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + face, level, GL_RGBA16F,
                               levelSize, levelSize, 0, GL_RGBA, GL_FLOAT, nullptr);
        }
    }

    m_gl->glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    m_gl->glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    m_gl->glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    m_gl->glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, levels > 1 ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
    m_gl->glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    m_gl->glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
    return tex;
}

unsigned int IBLUtil::createEnvironmentCubemap(const QStringList &faces, int *outSize)
{
    unsigned int tex = 0;
    m_gl->glGenTextures(1, &tex);
    m_gl->glBindTexture(GL_TEXTURE_CUBE_MAP, tex);
    m_gl->glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

    int imageSize = 0;
    for (int i = 0; i < 6 && i < faces.size(); ++i)
    {
        QImage image(faces.at(i));
        if (image.isNull())
        {
            qWarning() << "IBLUtil: 环境贴图加载失败" << faces.at(i);
            continue;
        }
        image = image.convertToFormat(QImage::Format_RGBA8888);
        if (imageSize == 0)
        {
            imageSize = image.width();
        }
        m_gl->glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGBA8,
                           image.width(), image.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, image.constBits());
    }

    if (outSize != nullptr)
    {
        *outSize = imageSize;
    }

    m_gl->glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    m_gl->glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    m_gl->glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    m_gl->glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    m_gl->glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    m_gl->glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
    return tex;
}

unsigned int IBLUtil::createIrradianceMap(unsigned int envCubemap, const QString &vs, const QString &fs, int size)
{
    const int mapSize = size > 0 ? size : 32;
    const unsigned int irradianceMap = createEmptyCubemap(mapSize, 1);

    ShaderUtil shader(vs, fs);

    unsigned int captureFBO = 0;
    unsigned int captureRBO = 0;
    m_gl->glGenFramebuffers(1, &captureFBO);
    m_gl->glGenRenderbuffers(1, &captureRBO);
    m_gl->glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);
    m_gl->glBindRenderbuffer(GL_RENDERBUFFER, captureRBO);
    m_gl->glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, mapSize, mapSize);
    m_gl->glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, captureRBO);

    QMatrix4x4 captureProjection;
    captureProjection.perspective(90.0f, 1.0f, 0.1f, 10.0f);

    QMatrix4x4 captureViews[6] = {
        lookAtDir(QVector3D(1, 0, 0), QVector3D(0, -1, 0)),
        lookAtDir(QVector3D(-1, 0, 0), QVector3D(0, -1, 0)),
        lookAtDir(QVector3D(0, 1, 0), QVector3D(0, 0, 1)),
        lookAtDir(QVector3D(0, -1, 0), QVector3D(0, 0, -1)),
        lookAtDir(QVector3D(0, 0, 1), QVector3D(0, -1, 0)),
        lookAtDir(QVector3D(0, 0, -1), QVector3D(0, -1, 0))};

    const GLboolean depthTest = m_gl->glIsEnabled(GL_DEPTH_TEST);
    const GLboolean cullFace = m_gl->glIsEnabled(GL_CULL_FACE);
    m_gl->glDisable(GL_DEPTH_TEST);
    m_gl->glDisable(GL_CULL_FACE);

    shader.bind();
    shader.setUniformValue("projection", captureProjection);
    shader.setUniformValue("environmentMap", 0);
    m_gl->glActiveTexture(GL_TEXTURE0);
    m_gl->glBindTexture(GL_TEXTURE_CUBE_MAP, envCubemap);

    m_gl->glViewport(0, 0, mapSize, mapSize);
    m_gl->glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);
    for (int i = 0; i < 6; ++i)
    {
        shader.setUniformValue("view", captureViews[i]);
        m_gl->glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                                     GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, irradianceMap, 0);
        m_gl->glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        renderCube();
    }
    shader.release();

    m_gl->glBindFramebuffer(GL_FRAMEBUFFER, 0);
    m_gl->glBindRenderbuffer(GL_RENDERBUFFER, 0);
    m_gl->glDeleteRenderbuffers(1, &captureRBO);
    m_gl->glDeleteFramebuffers(1, &captureFBO);
    m_gl->glBindTexture(GL_TEXTURE_CUBE_MAP, 0);

    if (depthTest)
    {
        m_gl->glEnable(GL_DEPTH_TEST);
    }
    if (cullFace)
    {
        m_gl->glEnable(GL_CULL_FACE);
    }

    return irradianceMap;
}

unsigned int IBLUtil::createPrefilterMap(unsigned int envCubemap, const QString &vs, const QString &fs,
                                         int size, int mipLevels, int sampleCount, int envResolution)
{
    const int mapSize = size > 0 ? size : 128;
    const int levels = std::max(1, mipLevels);
    const unsigned int prefilterMap = createEmptyCubemap(mapSize, levels);

    ShaderUtil shader(vs, fs);

    unsigned int captureFBO = 0;
    unsigned int captureRBO = 0;
    m_gl->glGenFramebuffers(1, &captureFBO);
    m_gl->glGenRenderbuffers(1, &captureRBO);
    m_gl->glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);
    m_gl->glBindRenderbuffer(GL_RENDERBUFFER, captureRBO);
    m_gl->glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, mapSize, mapSize);
    m_gl->glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, captureRBO);

    QMatrix4x4 captureProjection;
    captureProjection.perspective(90.0f, 1.0f, 0.1f, 10.0f);

    QMatrix4x4 captureViews[6] = {
        lookAtDir(QVector3D(1, 0, 0), QVector3D(0, -1, 0)),
        lookAtDir(QVector3D(-1, 0, 0), QVector3D(0, -1, 0)),
        lookAtDir(QVector3D(0, 1, 0), QVector3D(0, 0, 1)),
        lookAtDir(QVector3D(0, -1, 0), QVector3D(0, 0, -1)),
        lookAtDir(QVector3D(0, 0, 1), QVector3D(0, -1, 0)),
        lookAtDir(QVector3D(0, 0, -1), QVector3D(0, -1, 0))};

    const GLboolean depthTest = m_gl->glIsEnabled(GL_DEPTH_TEST);
    const GLboolean cullFace = m_gl->glIsEnabled(GL_CULL_FACE);
    m_gl->glDisable(GL_DEPTH_TEST);
    m_gl->glDisable(GL_CULL_FACE);

    shader.bind();
    shader.setUniformValue("projection", captureProjection);
    shader.setUniformValue("environmentMap", 0);
    shader.setUniformValue("sampleCount", sampleCount);
    shader.setUniformValue("resolution", static_cast<float>(envResolution > 0 ? envResolution : 512));
    m_gl->glActiveTexture(GL_TEXTURE0);
    m_gl->glBindTexture(GL_TEXTURE_CUBE_MAP, envCubemap);

    m_gl->glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);
    for (int mip = 0; mip < levels; ++mip)
    {
        const int mipSize = std::max(1, mapSize >> mip);
        m_gl->glBindRenderbuffer(GL_RENDERBUFFER, captureRBO);
        m_gl->glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, mipSize, mipSize);
        m_gl->glViewport(0, 0, mipSize, mipSize);

        const float roughness = levels > 1 ? static_cast<float>(mip) / (levels - 1) : 0.0f;
        shader.setUniformValue("roughness", roughness);

        for (int i = 0; i < 6; ++i)
        {
            shader.setUniformValue("view", captureViews[i]);
            m_gl->glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                                         GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, prefilterMap, mip);
            m_gl->glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            renderCube();
        }
    }
    shader.release();

    m_gl->glBindFramebuffer(GL_FRAMEBUFFER, 0);
    m_gl->glBindRenderbuffer(GL_RENDERBUFFER, 0);
    m_gl->glDeleteRenderbuffers(1, &captureRBO);
    m_gl->glDeleteFramebuffers(1, &captureFBO);
    m_gl->glBindTexture(GL_TEXTURE_CUBE_MAP, 0);

    if (depthTest)
    {
        m_gl->glEnable(GL_DEPTH_TEST);
    }
    if (cullFace)
    {
        m_gl->glEnable(GL_CULL_FACE);
    }

    return prefilterMap;
}

unsigned int IBLUtil::createBRDFLUT(const QString &vs, const QString &fs, int size)
{
    const int lutSize = size > 0 ? size : 512;

    unsigned int brdfLUT = 0;
    m_gl->glGenTextures(1, &brdfLUT);
    m_gl->glBindTexture(GL_TEXTURE_2D, brdfLUT);
    m_gl->glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, lutSize, lutSize, 0, GL_RGBA, GL_FLOAT, nullptr);
    m_gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    m_gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    m_gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    m_gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    unsigned int captureFBO = 0;
    m_gl->glGenFramebuffers(1, &captureFBO);
    m_gl->glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);
    m_gl->glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, brdfLUT, 0);

    const GLboolean depthTest = m_gl->glIsEnabled(GL_DEPTH_TEST);
    m_gl->glDisable(GL_DEPTH_TEST);

    ShaderUtil shader(vs, fs);
    shader.bind();
    m_gl->glViewport(0, 0, lutSize, lutSize);
    m_gl->glClear(GL_COLOR_BUFFER_BIT);
    renderQuad();
    shader.release();

    m_gl->glBindFramebuffer(GL_FRAMEBUFFER, 0);
    m_gl->glDeleteFramebuffers(1, &captureFBO);
    m_gl->glBindTexture(GL_TEXTURE_2D, 0);

    if (depthTest)
    {
        m_gl->glEnable(GL_DEPTH_TEST);
    }

    return brdfLUT;
}

void IBLUtil::renderSkybox(unsigned int cubemap, const QMatrix4x4 &projection, const QMatrix4x4 &view)
{
    m_gl->glDepthFunc(GL_LEQUAL);
    m_gl->glDepthMask(GL_FALSE);
    m_gl->glDisable(GL_CULL_FACE);

    // 天空盒永远在相机位置渲染，去掉视图矩阵的平移
    QMatrix4x4 skyboxView = view;
    skyboxView.setColumn(3, QVector4D(0.0f, 0.0f, 0.0f, 1.0f));

    m_skyboxShader->bind();
    m_skyboxShader->setUniformValue("projection", projection);
    m_skyboxShader->setUniformValue("view", skyboxView);
    m_skyboxShader->setUniformValue("skybox", 0);

    m_gl->glActiveTexture(GL_TEXTURE0);
    m_gl->glBindTexture(GL_TEXTURE_CUBE_MAP, cubemap);
    renderCube();

    m_skyboxShader->release();

    m_gl->glDepthMask(GL_TRUE);
    m_gl->glDepthFunc(GL_LESS);
    m_gl->glEnable(GL_CULL_FACE);
}
