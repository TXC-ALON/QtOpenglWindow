#include "Deferred_shading_volumes.h"
#include "GeometryUtil.h"

#include <QImage>
#include <QVBoxLayout>
#include <algorithm>
#include <cmath>
#include <iostream>

Deferred_shading_volumes::Deferred_shading_volumes(QWidget *parent)
    : GLWidget(parent),
      m_camera(this)
{
    m_camera.setCameraPos(QVector3D(0.0f, 3.2f, 9.5f));
    m_camera.setYawAngle(-90.0f);
    m_camera.setPitchAngle(-14.0f);

    m_objects.push_back({QVector3D(0.0f, -0.05f, 0.0f), QVector3D(14.0f, 0.1f, 14.0f), 0.0f});
    m_objects.push_back({QVector3D(-2.2f, 0.5f, 0.4f), QVector3D(1.0f, 1.0f, 1.0f), 12.0f});
    m_objects.push_back({QVector3D(-0.2f, 0.75f, -1.6f), QVector3D(1.5f, 1.5f, 1.5f), -8.0f});
    m_objects.push_back({QVector3D(2.1f, 0.5f, 0.8f), QVector3D(1.0f, 1.0f, 1.0f), 25.0f});
    m_objects.push_back({QVector3D(2.9f, 1.5f, -1.9f), QVector3D(0.6f, 3.0f, 0.6f), 0.0f});
    m_objects.push_back({QVector3D(-3.4f, 1.2f, -2.6f), QVector3D(0.7f, 2.4f, 0.7f), 0.0f});

    createLights();
}

Deferred_shading_volumes::~Deferred_shading_volumes()
{
    makeCurrent();

    destroyGBuffer();

    if (m_lightingTexture != 0)
    {
        glDeleteTextures(1, &m_lightingTexture);
        m_lightingTexture = 0;
    }
    if (m_lightingFBO != 0)
    {
        glDeleteFramebuffers(1, &m_lightingFBO);
        m_lightingFBO = 0;
    }
    m_cubeVBO.destroy();
    m_cubeVAO.destroy();
    m_quadVBO.destroy();
    m_quadVAO.destroy();
    m_sphereVBO.destroy();
    m_sphereVAO.destroy();
    m_lightVBO.destroy();
    m_lightVAO.destroy();

    m_diffuseMap.reset();
    m_gBufferShader.reset();
    m_volumeShader.reset();
    m_finalShader.reset();
    m_lightBoxShader.reset();

    doneCurrent();
}

void Deferred_shading_volumes::initializeGL()
{
    initializeOpenGLFunctions();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    // G-Buffer 与光源盒子复用 5.8 的着色器，这里只加光体积相关的
    m_gBufferShader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/08_Deferred/g_buffer.vs",
                                                   ":/Resources/shaders/05_Advanced_Lighting/08_Deferred/g_buffer.fs");
    m_lightBoxShader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/08_Deferred/light_box.vs",
                                                    ":/Resources/shaders/05_Advanced_Lighting/08_Deferred/light_box.fs");
    m_volumeShader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/09_Light_Volumes/volume_lighting.vs",
                                                  ":/Resources/shaders/05_Advanced_Lighting/09_Light_Volumes/volume_lighting.fs");
    m_finalShader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/09_Light_Volumes/volume_final.vs",
                                                 ":/Resources/shaders/05_Advanced_Lighting/09_Light_Volumes/volume_final.fs");

    m_diffuseMap = std::make_unique<QOpenGLTexture>(QImage(":/Resources/textures/container2.png").mirrored());
    m_diffuseMap->setWrapMode(QOpenGLTexture::Repeat);
    m_diffuseMap->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
    m_diffuseMap->setMagnificationFilter(QOpenGLTexture::Linear);

    createMeshes();
    createGBuffer();
}

void Deferred_shading_volumes::createMeshes()
{
    // 立方体
    {
        std::vector<float> vertices = GeometryUtil::createCubeUV(1.0f);
        m_cubeVertexCount = static_cast<int>(vertices.size() / 8);

        m_cubeVAO.create();
        m_cubeVAO.bind();

        m_cubeVBO.create();
        m_cubeVBO.bind();
        m_cubeVBO.allocate(vertices.data(), static_cast<int>(vertices.size() * sizeof(float)));

        m_gBufferShader->bind();
        m_gBufferShader->enableAttributeArray(0);
        m_gBufferShader->setAttributeBuffer(0, GL_FLOAT, 0, 3, 8 * sizeof(float));
        m_gBufferShader->enableAttributeArray(1);
        m_gBufferShader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 3, 8 * sizeof(float));
        m_gBufferShader->enableAttributeArray(2);
        m_gBufferShader->setAttributeBuffer(2, GL_FLOAT, 6 * sizeof(float), 2, 8 * sizeof(float));

        m_cubeVAO.release();
    }

    // 全屏四边形
    {
        std::vector<float> vertices = GeometryUtil::createFullscreenQuad();

        m_quadVAO.create();
        m_quadVAO.bind();

        m_quadVBO.create();
        m_quadVBO.bind();
        m_quadVBO.allocate(vertices.data(), static_cast<int>(vertices.size() * sizeof(float)));

        m_finalShader->bind();
        m_finalShader->enableAttributeArray(0);
        m_finalShader->setAttributeBuffer(0, GL_FLOAT, 0, 3, 5 * sizeof(float));
        m_finalShader->enableAttributeArray(1);
        m_finalShader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 2, 5 * sizeof(float));

        m_quadVAO.release();
    }

    // 光源体积用球体
    {
        std::vector<float> vertices = GeometryUtil::createSphere(1.0f, 32, 16);
        m_sphereVertexCount = static_cast<int>(vertices.size() / 8);

        m_sphereVAO.create();
        m_sphereVAO.bind();

        m_sphereVBO.create();
        m_sphereVBO.bind();
        m_sphereVBO.allocate(vertices.data(), static_cast<int>(vertices.size() * sizeof(float)));

        m_volumeShader->bind();
        m_volumeShader->enableAttributeArray(0);
        m_volumeShader->setAttributeBuffer(0, GL_FLOAT, 0, 3, 8 * sizeof(float));

        m_sphereVAO.release();
    }

    // 光源小方块
    {
        std::vector<float> vertices = GeometryUtil::createSkyboxCube();

        m_lightVAO.create();
        m_lightVAO.bind();

        m_lightVBO.create();
        m_lightVBO.bind();
        m_lightVBO.allocate(vertices.data(), static_cast<int>(vertices.size() * sizeof(float)));

        m_lightBoxShader->bind();
        m_lightBoxShader->enableAttributeArray(0);
        m_lightBoxShader->setAttributeBuffer(0, GL_FLOAT, 0, 3, 3 * sizeof(float));

        m_lightVAO.release();
    }
}

void Deferred_shading_volumes::createLights()
{
    m_lightPositions.clear();
    m_lightColors.clear();

    const int nx = 4;
    const int ny = 2;
    const int nz = 4;

    for (int i = 0; i < nx * ny * nz; ++i)
    {
        const int ix = i % nx;
        const int iy = (i / nx) % ny;
        const int iz = i / (nx * ny);

        m_lightPositions.push_back(QVector3D((ix - 1.5f) * 2.1f,
                                             0.9f + iy * 1.2f,
                                             (iz - 1.5f) * 2.1f - 1.0f));

        const float r = 0.45f + 0.55f * std::fabs(std::sin(i * 0.73f));
        const float g = 0.45f + 0.55f * std::fabs(std::sin(i * 1.31f + 1.0f));
        const float b = 0.45f + 0.55f * std::fabs(std::sin(i * 2.07f + 2.0f));
        m_lightColors.push_back(QVector3D(r, g, b));
    }
}

void Deferred_shading_volumes::createGBuffer()
{
    destroyGBuffer();

    m_bufferWidth = std::max(1, static_cast<int>(width() * devicePixelRatioF()));
    m_bufferHeight = std::max(1, static_cast<int>(height() * devicePixelRatioF()));

    glGenFramebuffers(1, &m_gBufferFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, m_gBufferFBO);

    glGenTextures(1, &m_gPosition);
    glBindTexture(GL_TEXTURE_2D, m_gPosition);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, m_bufferWidth, m_bufferHeight, 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_gPosition, 0);

    glGenTextures(1, &m_gNormal);
    glBindTexture(GL_TEXTURE_2D, m_gNormal);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, m_bufferWidth, m_bufferHeight, 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, m_gNormal, 0);

    glGenTextures(1, &m_gAlbedoSpec);
    glBindTexture(GL_TEXTURE_2D, m_gAlbedoSpec);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_bufferWidth, m_bufferHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D, m_gAlbedoSpec, 0);

    const GLenum attachments[3] = {GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1, GL_COLOR_ATTACHMENT2};
    glDrawBuffers(3, attachments);

    // 深度 + 模板，供光源体积的模板测试使用
    glGenRenderbuffers(1, &m_rboDepthStencil);
    glBindRenderbuffer(GL_RENDERBUFFER, m_rboDepthStencil);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, m_bufferWidth, m_bufferHeight);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_rboDepthStencil);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        std::cout << "Deferred_shading_volumes: G-Buffer 不完整" << std::endl;
    }

    // 光照累加缓冲：模板测试必须在同一张 FBO 上做，
    // 所以这里既带颜色附件，也带一份 depth-stencil（深度由 G-Buffer blit 过来）
    glGenFramebuffers(1, &m_lightingFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, m_lightingFBO);
    glGenTextures(1, &m_lightingTexture);
    glBindTexture(GL_TEXTURE_2D, m_lightingTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, m_bufferWidth, m_bufferHeight, 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_lightingTexture, 0);

    glGenRenderbuffers(1, &m_rboLightingDepthStencil);
    glBindRenderbuffer(GL_RENDERBUFFER, m_rboLightingDepthStencil);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, m_bufferWidth, m_bufferHeight);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_rboLightingDepthStencil);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        std::cout << "Deferred_shading_volumes: 光照缓冲不完整" << std::endl;
    }

    glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());
}

void Deferred_shading_volumes::destroyGBuffer()
{
    if (m_gPosition != 0)
    {
        glDeleteTextures(1, &m_gPosition);
        m_gPosition = 0;
    }
    if (m_gNormal != 0)
    {
        glDeleteTextures(1, &m_gNormal);
        m_gNormal = 0;
    }
    if (m_gAlbedoSpec != 0)
    {
        glDeleteTextures(1, &m_gAlbedoSpec);
        m_gAlbedoSpec = 0;
    }
    if (m_rboDepthStencil != 0)
    {
        glDeleteRenderbuffers(1, &m_rboDepthStencil);
        m_rboDepthStencil = 0;
    }
    if (m_rboLightingDepthStencil != 0)
    {
        glDeleteRenderbuffers(1, &m_rboLightingDepthStencil);
        m_rboLightingDepthStencil = 0;
    }
    if (m_gBufferFBO != 0)
    {
        glDeleteFramebuffers(1, &m_gBufferFBO);
        m_gBufferFBO = 0;
    }
}

void Deferred_shading_volumes::resizeGL(int w, int h)
{
    Q_UNUSED(w);
    Q_UNUSED(h);
    if (m_gBufferFBO != 0)
    {
        createGBuffer();
    }
}

void Deferred_shading_volumes::geometryPass(const QMatrix4x4 &projection, const QMatrix4x4 &view)
{
    glBindFramebuffer(GL_FRAMEBUFFER, m_gBufferFBO);
    glViewport(0, 0, m_bufferWidth, m_bufferHeight);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

    m_gBufferShader->bind();
    m_gBufferShader->setUniformValue("projection", projection);
    m_gBufferShader->setUniformValue("view", view);
    m_gBufferShader->setUniformValue("diffuseTexture", 0);
    m_gBufferShader->setUniformValue("specularStrength", m_specularStrength);

    glActiveTexture(GL_TEXTURE0);
    m_diffuseMap->bind();

    m_cubeVAO.bind();
    for (const SceneObject &obj : m_objects)
    {
        QMatrix4x4 model;
        model.translate(obj.position);
        model.rotate(obj.rotateY, 0.0f, 1.0f, 0.0f);
        model.scale(obj.scale);
        m_gBufferShader->setUniformValue("model", model);
        glDrawArrays(GL_TRIANGLES, 0, m_cubeVertexCount);
    }
    m_cubeVAO.release();

    m_diffuseMap->release();
    m_gBufferShader->release();
}

void Deferred_shading_volumes::lightVolumePass(const QMatrix4x4 &projection, const QMatrix4x4 &view)
{
    // 清空光照缓冲，并把 G-Buffer 的深度搬过来：
    // 模板 pass 要靠这份深度判断“光体积是否被场景挡住”，
    // 而模板值只在同一张 FBO 内有效，所以光照累加也在这张 FBO 上做。
    glBindFramebuffer(GL_FRAMEBUFFER, m_lightingFBO);
    glViewport(0, 0, m_bufferWidth, m_bufferHeight);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glBindFramebuffer(GL_READ_FRAMEBUFFER, m_gBufferFBO);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, m_lightingFBO);
    glBlitFramebuffer(0, 0, m_bufferWidth, m_bufferHeight,
                      0, 0, m_bufferWidth, m_bufferHeight,
                      GL_DEPTH_BUFFER_BIT, GL_NEAREST);
    glBindFramebuffer(GL_FRAMEBUFFER, m_lightingFBO);

    const int count = std::min<int>(m_lightCount, static_cast<int>(m_lightPositions.size()));

    m_volumeShader->bind();
    m_volumeShader->setUniformValue("projection", projection);
    m_volumeShader->setUniformValue("view", view);
    m_volumeShader->setUniformValue("gPosition", 0);
    m_volumeShader->setUniformValue("gNormal", 1);
    m_volumeShader->setUniformValue("gAlbedoSpec", 2);
    m_volumeShader->setUniformValue("screenSize", QVector2D(m_bufferWidth, m_bufferHeight));
    m_volumeShader->setUniformValue("viewPos", m_camera.getCameraPos());
    m_volumeShader->setUniformValue("intensity", m_lightIntensity);
    m_volumeShader->setUniformValue("specularStrength", m_specularStrength);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_gPosition);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_gNormal);
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, m_gAlbedoSpec);
    glActiveTexture(GL_TEXTURE0);

    glEnable(GL_STENCIL_TEST);
    glStencilMask(0xFF);
    glStencilOpSeparate(GL_BACK, GL_KEEP, GL_INCR_WRAP, GL_KEEP);
    glStencilOpSeparate(GL_FRONT, GL_KEEP, GL_DECR_WRAP, GL_KEEP);
    glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
    glStencilFunc(GL_ALWAYS, 0, 0);

    m_sphereVAO.bind();

    for (int i = 0; i < count; ++i)
    {
        QMatrix4x4 model;
        model.translate(m_lightPositions[i]);
        model.scale(m_lightRadius);
        m_volumeShader->setUniformValue("model", model);
        m_volumeShader->setUniformValue("lightPosition", m_lightPositions[i]);
        m_volumeShader->setUniformValue("lightColor", m_lightColors[i]);

        // 1) 模板 pass：只写模板不写颜色，也不写深度。
        //    背面 +1、正面 -1，被场景挡住的片段过不了深度测试、不改模板，
        //    于是模板值非 0 的像素正好是“体积内部且没被遮挡”的那部分。
        glClear(GL_STENCIL_BUFFER_BIT);
        glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
        glDepthMask(GL_FALSE); // 不能写深度，否则下一个光源的遮挡判断会被上一个光源的体积污染
        glEnable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);
        glStencilFunc(GL_ALWAYS, 0, 0);
        glStencilOpSeparate(GL_BACK, GL_KEEP, GL_INCR_WRAP, GL_KEEP);
        glStencilOpSeparate(GL_FRONT, GL_KEEP, GL_DECR_WRAP, GL_KEEP);
        glDrawArrays(GL_TRIANGLES, 0, m_sphereVertexCount);

        // 2) 光照 pass：模板值非 0 才着色，加法混合累加
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        glDisable(GL_DEPTH_TEST);
        glEnable(GL_BLEND);
        glBlendFunc(GL_ONE, GL_ONE);
        glEnable(GL_CULL_FACE);
        glCullFace(GL_FRONT);
        glStencilFunc(GL_NOTEQUAL, 0, 0xFF);
        glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
        glDrawArrays(GL_TRIANGLES, 0, m_sphereVertexCount);
    }

    m_sphereVAO.release();

    glDisable(GL_STENCIL_TEST);
    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);
    glEnable(GL_DEPTH_TEST);
    glCullFace(GL_BACK);
    m_volumeShader->release();
}

void Deferred_shading_volumes::compositePass()
{
    glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());
    glViewport(0, 0, static_cast<int>(width() * devicePixelRatioF()), static_cast<int>(height() * devicePixelRatioF()));

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glClearColor(0.02f, 0.02f, 0.03f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    m_finalShader->bind();

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_lightingTexture);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_gAlbedoSpec);
    glActiveTexture(GL_TEXTURE0);

    m_finalShader->setUniformValue("lightingTexture", 0);
    m_finalShader->setUniformValue("gAlbedoSpec", 1);
    m_finalShader->setUniformValue("ambientStrength", m_ambientStrength);
    m_finalShader->setUniformValue("gammaCorrect", m_gammaCorrect);

    drawQuad();

    m_finalShader->release();
}

void Deferred_shading_volumes::drawQuad()
{
    m_quadVAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, 6);
    m_quadVAO.release();
}

void Deferred_shading_volumes::drawSphere()
{
    m_sphereVAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, m_sphereVertexCount);
    m_sphereVAO.release();
}

void Deferred_shading_volumes::drawLightBoxes(const QMatrix4x4 &projection, const QMatrix4x4 &view)
{
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    m_lightBoxShader->bind();
    m_lightBoxShader->setUniformValue("projection", projection);
    m_lightBoxShader->setUniformValue("view", view);

    m_lightVAO.bind();
    const int count = std::min<int>(m_lightCount, static_cast<int>(m_lightPositions.size()));
    for (int i = 0; i < count; ++i)
    {
        QMatrix4x4 model;
        model.translate(m_lightPositions[i]);
        model.scale(0.12f);
        m_lightBoxShader->setUniformValue("model", model);
        m_lightBoxShader->setUniformValue("lightColor", m_lightColors[i]);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }
    m_lightVAO.release();

    m_lightBoxShader->release();
}

void Deferred_shading_volumes::paintGL()
{
    const int expectedW = std::max(1, static_cast<int>(width() * devicePixelRatioF()));
    const int expectedH = std::max(1, static_cast<int>(height() * devicePixelRatioF()));
    if (m_gBufferFBO == 0 || expectedW != m_bufferWidth || expectedH != m_bufferHeight)
    {
        createGBuffer();
    }

    QMatrix4x4 projection;
    projection.perspective(m_camera.getFov(), static_cast<float>(width()) / static_cast<float>(std::max(1, height())), 0.1f, 100.0f);
    QMatrix4x4 view = m_camera.getViewMatrix();

    geometryPass(projection, view);
    lightVolumePass(projection, view);
    compositePass();

    if (m_showLights)
    {
        drawLightBoxes(projection, view);
    }
}

bool Deferred_shading_volumes::event(QEvent *e)
{
    m_camera.handle(e);
    return QWidget::event(e);
}

QWidget *Deferred_shading_volumes::createControlPanel()
{
    m_sliders.clear();

    QWidget *panel = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(panel);

    QLabel *title = new QLabel(QStringLiteral("延迟着色·光源体积：只渲染光源影响的球体"), panel);
    title->setWordWrap(true);
    layout->addWidget(title);

    m_cb_show_lights = new QCheckBox(QStringLiteral("显示光源"), panel);
    m_cb_show_lights->setChecked(m_showLights);
    layout->addWidget(m_cb_show_lights);
    connect(m_cb_show_lights, &QCheckBox::stateChanged, this, &Deferred_shading_volumes::onShowLightsChanged);

    m_cb_gamma = new QCheckBox(QStringLiteral("伽马校正"), panel);
    m_cb_gamma->setChecked(m_gammaCorrect);
    layout->addWidget(m_cb_gamma);
    connect(m_cb_gamma, &QCheckBox::stateChanged, this, &Deferred_shading_volumes::onGammaChanged);

    QStringList text;
    text << QStringLiteral("光源数量:")
         << QStringLiteral("光源强度:")
         << QStringLiteral("环境光:")
         << QStringLiteral("光源半径:");

    std::vector<float> values = {static_cast<float>(m_lightCount), m_lightIntensity, m_ambientStrength, m_lightRadius};
    std::vector<std::vector<double>> ranges = {{1, 32}, {0, 3}, {0, 0.5}, {0.5, 10}};
    std::vector<double> steps = {1, 0.01, 0.001, 0.1};

    for (int i = 0; i < text.size(); ++i)
    {
        SliderWithLabel *slider = new SliderWithLabel(text[i], ranges[i][0], ranges[i][1], steps[i], values[i], panel, -1, -1);
        layout->addWidget(slider);
        m_sliders.push_back(slider);
        connect(slider, SIGNAL(slider_valueChanged()), this, SLOT(onSliderValueChanged()));
    }

    m_infoLabel = new QLabel(panel);
    m_infoLabel->setWordWrap(true);
    m_infoLabel->setText(QStringLiteral("每个光源先写模板（不写颜色），再按模板值做一次加法混合。\n半径越小，画的光体积越小，省下的填充率越多。"));
    layout->addWidget(m_infoLabel);

    QSpacerItem *spacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);
    layout->addItem(spacer);

    return panel;
}

void Deferred_shading_volumes::onSliderValueChanged()
{
    if (m_sliders.size() < 4)
    {
        return;
    }
    m_lightCount = static_cast<int>(m_sliders[0]->getValue());
    m_lightIntensity = m_sliders[1]->getValue();
    m_ambientStrength = m_sliders[2]->getValue();
    m_lightRadius = m_sliders[3]->getValue();

    if (m_infoLabel)
    {
        m_infoLabel->setText(QStringLiteral("当前光源 %1 个，光体积半径 %2。\n模板测试保证每个像素对每个光源只算一次。")
                                 .arg(m_lightCount)
                                 .arg(m_lightRadius, 0, 'f', 1));
    }

    update();
}

void Deferred_shading_volumes::onShowLightsChanged(int state)
{
    m_showLights = (state == Qt::Checked);
    update();
}

void Deferred_shading_volumes::onGammaChanged(int state)
{
    m_gammaCorrect = (state == Qt::Checked);
    update();
}
