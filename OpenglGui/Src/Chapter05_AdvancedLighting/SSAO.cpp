#include "SSAO.h"
#include "GeometryUtil.h"

#include <QImage>
#include <QVBoxLayout>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <random>

SSAO::SSAO(QWidget *parent)
    : GLWidget(parent),
      m_camera(this)
{
    m_camera.setCameraPos(QVector3D(0.0f, 3.0f, 8.5f));
    m_camera.setYawAngle(-90.0f);
    m_camera.setPitchAngle(-16.0f);

    m_objects.push_back({QVector3D(0.0f, -0.05f, 0.0f), QVector3D(14.0f, 0.1f, 14.0f), 0.0f});
    m_objects.push_back({QVector3D(-2.0f, 0.5f, 0.2f), QVector3D(1.0f, 1.0f, 1.0f), 12.0f});
    m_objects.push_back({QVector3D(0.4f, 0.6f, -1.8f), QVector3D(1.2f, 1.2f, 1.2f), -8.0f});
    m_objects.push_back({QVector3D(2.2f, 0.5f, 0.6f), QVector3D(1.0f, 1.0f, 1.0f), 25.0f});
    m_objects.push_back({QVector3D(1.1f, 1.35f, 0.9f), QVector3D(0.7f, 0.7f, 0.7f), -15.0f});
    m_objects.push_back({QVector3D(-0.9f, 1.4f, 1.1f), QVector3D(0.8f, 0.8f, 0.8f), 20.0f});

    createLights();
}

SSAO::~SSAO()
{
    makeCurrent();

    destroyGBuffer();

    if (m_ssaoColorBuffer != 0)
    {
        glDeleteTextures(1, &m_ssaoColorBuffer);
        m_ssaoColorBuffer = 0;
    }
    if (m_ssaoFBO != 0)
    {
        glDeleteFramebuffers(1, &m_ssaoFBO);
        m_ssaoFBO = 0;
    }
    if (m_ssaoBlurColorBuffer != 0)
    {
        glDeleteTextures(1, &m_ssaoBlurColorBuffer);
        m_ssaoBlurColorBuffer = 0;
    }
    if (m_ssaoBlurFBO != 0)
    {
        glDeleteFramebuffers(1, &m_ssaoBlurFBO);
        m_ssaoBlurFBO = 0;
    }

    if (m_noiseTextureId != 0)
    {
        glDeleteTextures(1, &m_noiseTextureId);
        m_noiseTextureId = 0;
    }

    m_cubeVBO.destroy();
    m_cubeVAO.destroy();
    m_quadVBO.destroy();
    m_quadVAO.destroy();
    m_lightVBO.destroy();
    m_lightVAO.destroy();

    m_diffuseMap.reset();
    m_gBufferShader.reset();
    m_ssaoShader.reset();
    m_blurShader.reset();
    m_lightingShader.reset();
    m_lightBoxShader.reset();

    doneCurrent();
}

void SSAO::initializeGL()
{
    initializeOpenGLFunctions();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    m_gBufferShader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/10_SSAO/g_buffer.vs",
                                                   ":/Resources/shaders/05_Advanced_Lighting/10_SSAO/g_buffer.fs");
    m_ssaoShader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/10_SSAO/ssao.vs",
                                                ":/Resources/shaders/05_Advanced_Lighting/10_SSAO/ssao.fs");
    m_blurShader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/10_SSAO/ssao_blur.vs",
                                                ":/Resources/shaders/05_Advanced_Lighting/10_SSAO/ssao_blur.fs");
    m_lightingShader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/10_SSAO/ssao_lighting.vs",
                                                    ":/Resources/shaders/05_Advanced_Lighting/10_SSAO/ssao_lighting.fs");
    m_lightBoxShader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/08_Deferred/light_box.vs",
                                                    ":/Resources/shaders/05_Advanced_Lighting/08_Deferred/light_box.fs");

    m_diffuseMap = std::make_unique<QOpenGLTexture>(QImage(":/Resources/textures/container2.png").mirrored());
    m_diffuseMap->setWrapMode(QOpenGLTexture::Repeat);
    m_diffuseMap->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
    m_diffuseMap->setMagnificationFilter(QOpenGLTexture::Linear);

    createKernel();
    createNoiseTexture();
    createMeshes();
    createGBuffer();
}

void SSAO::createLights()
{
    m_lightPositions.clear();
    m_lightColors.clear();

    m_lightPositions.push_back(QVector3D(-3.0f, 2.6f, 3.0f));
    m_lightColors.push_back(QVector3D(1.0f, 0.95f, 0.85f));

    m_lightPositions.push_back(QVector3D(3.2f, 2.2f, 2.0f));
    m_lightColors.push_back(QVector3D(0.55f, 0.75f, 1.0f));

    m_lightPositions.push_back(QVector3D(0.0f, 3.4f, -3.5f));
    m_lightColors.push_back(QVector3D(1.0f, 0.75f, 0.5f));

    m_lightPositions.push_back(QVector3D(-1.5f, 1.2f, 4.2f));
    m_lightColors.push_back(QVector3D(0.9f, 0.9f, 1.0f));
}

void SSAO::createKernel()
{
    // 半球采样核：z 朝向法线，越靠近原点越密集
    m_kernel.clear();
    std::uniform_real_distribution<float> randomFloats(0.0f, 1.0f);
    std::default_random_engine generator(20261128u);

    for (int i = 0; i < 64; ++i)
    {
        QVector3D sample(randomFloats(generator) * 2.0f - 1.0f,
                         randomFloats(generator) * 2.0f - 1.0f,
                         randomFloats(generator));
        sample.normalize();
        sample *= randomFloats(generator);

        // 让采样点更多落在靠近原点的位置（权重曲线）
        float scale = static_cast<float>(i) / 64.0f;
        scale = 0.1f + 0.9f * scale * scale;
        sample *= scale;

        m_kernel.push_back(sample);
    }
}

void SSAO::createNoiseTexture()
{
    // 4x4 随机旋转向量，平铺在屏幕上让采样核绕法线随机转，消除规则条纹
    std::uniform_real_distribution<float> randomFloats(0.0f, 1.0f);
    std::default_random_engine generator(424242u);

    std::vector<float> noiseData(16 * 4);
    for (int i = 0; i < 16; ++i)
    {
        QVector3D noise(randomFloats(generator) * 2.0f - 1.0f,
                        randomFloats(generator) * 2.0f - 1.0f,
                        0.0f);
        noise.normalize();
        noiseData[i * 4 + 0] = noise.x();
        noiseData[i * 4 + 1] = noise.y();
        noiseData[i * 4 + 2] = noise.z();
        noiseData[i * 4 + 3] = 0.0f;
    }

    glGenTextures(1, &m_noiseTextureId);
    glBindTexture(GL_TEXTURE_2D, m_noiseTextureId);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, 4, 4, 0, GL_RGBA, GL_FLOAT, noiseData.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
}

void SSAO::createMeshes()
{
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

    {
        std::vector<float> vertices = GeometryUtil::createFullscreenQuad();

        m_quadVAO.create();
        m_quadVAO.bind();

        m_quadVBO.create();
        m_quadVBO.bind();
        m_quadVBO.allocate(vertices.data(), static_cast<int>(vertices.size() * sizeof(float)));

        m_ssaoShader->bind();
        m_ssaoShader->enableAttributeArray(0);
        m_ssaoShader->setAttributeBuffer(0, GL_FLOAT, 0, 3, 5 * sizeof(float));
        m_ssaoShader->enableAttributeArray(1);
        m_ssaoShader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 2, 5 * sizeof(float));

        m_quadVAO.release();
    }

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

void SSAO::createGBuffer()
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

    glGenTextures(1, &m_gAlbedo);
    glBindTexture(GL_TEXTURE_2D, m_gAlbedo);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_bufferWidth, m_bufferHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D, m_gAlbedo, 0);

    const GLenum attachments[3] = {GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1, GL_COLOR_ATTACHMENT2};
    glDrawBuffers(3, attachments);

    glGenRenderbuffers(1, &m_rboDepth);
    glBindRenderbuffer(GL_RENDERBUFFER, m_rboDepth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, m_bufferWidth, m_bufferHeight);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_rboDepth);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        std::cout << "SSAO: G-Buffer 不完整" << std::endl;
    }

    // SSAO 缓冲
    glGenFramebuffers(1, &m_ssaoFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, m_ssaoFBO);
    glGenTextures(1, &m_ssaoColorBuffer);
    glBindTexture(GL_TEXTURE_2D, m_ssaoColorBuffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R16F, m_bufferWidth, m_bufferHeight, 0, GL_RED, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_ssaoColorBuffer, 0);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        std::cout << "SSAO: AO 缓冲不完整" << std::endl;
    }

    // 模糊缓冲
    glGenFramebuffers(1, &m_ssaoBlurFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, m_ssaoBlurFBO);
    glGenTextures(1, &m_ssaoBlurColorBuffer);
    glBindTexture(GL_TEXTURE_2D, m_ssaoBlurColorBuffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R16F, m_bufferWidth, m_bufferHeight, 0, GL_RED, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_ssaoBlurColorBuffer, 0);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        std::cout << "SSAO: 模糊缓冲不完整" << std::endl;
    }

    glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());
}

void SSAO::destroyGBuffer()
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
    if (m_gAlbedo != 0)
    {
        glDeleteTextures(1, &m_gAlbedo);
        m_gAlbedo = 0;
    }
    if (m_rboDepth != 0)
    {
        glDeleteRenderbuffers(1, &m_rboDepth);
        m_rboDepth = 0;
    }
    if (m_gBufferFBO != 0)
    {
        glDeleteFramebuffers(1, &m_gBufferFBO);
        m_gBufferFBO = 0;
    }
}

void SSAO::resizeGL(int w, int h)
{
    Q_UNUSED(w);
    Q_UNUSED(h);
    if (m_gBufferFBO != 0)
    {
        createGBuffer();
    }
}

void SSAO::geometryPass(const QMatrix4x4 &projection, const QMatrix4x4 &view)
{
    glBindFramebuffer(GL_FRAMEBUFFER, m_gBufferFBO);
    glViewport(0, 0, m_bufferWidth, m_bufferHeight);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    m_gBufferShader->bind();
    m_gBufferShader->setUniformValue("projection", projection);
    m_gBufferShader->setUniformValue("view", view);
    m_gBufferShader->setUniformValue("diffuseTexture", 0);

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

void SSAO::ssaoPass(const QMatrix4x4 &projection, const QMatrix4x4 &view)
{
    glBindFramebuffer(GL_FRAMEBUFFER, m_ssaoFBO);
    glViewport(0, 0, m_bufferWidth, m_bufferHeight);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glClear(GL_COLOR_BUFFER_BIT);

    m_ssaoShader->bind();

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_gPosition);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_gNormal);
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, m_noiseTextureId);
    glActiveTexture(GL_TEXTURE0);

    m_ssaoShader->setUniformValue("gPosition", 0);
    m_ssaoShader->setUniformValue("gNormal", 1);
    m_ssaoShader->setUniformValue("texNoise", 2);
    m_ssaoShader->setUniformValue("viewProj", projection * view);
    m_ssaoShader->setUniformValue("cameraPos", m_camera.getCameraPos());
    m_ssaoShader->setUniformValue("kernelSize", std::min<int>(m_kernelSize, static_cast<int>(m_kernel.size())));
    m_ssaoShader->setUniformValue("radius", m_radius);
    m_ssaoShader->setUniformValue("bias", m_bias);
    m_ssaoShader->setUniformValue("noiseScale", QVector2D(m_bufferWidth / 4.0f, m_bufferHeight / 4.0f));
    m_ssaoShader->setUniformValueArray("samples", m_kernel.data(), static_cast<int>(m_kernel.size()));

    m_quadVAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, 6);
    m_quadVAO.release();

    m_ssaoShader->release();
}

void SSAO::blurPass()
{
    glBindFramebuffer(GL_FRAMEBUFFER, m_ssaoBlurFBO);
    glViewport(0, 0, m_bufferWidth, m_bufferHeight);
    glDisable(GL_DEPTH_TEST);
    glClear(GL_COLOR_BUFFER_BIT);

    m_blurShader->bind();

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_ssaoColorBuffer);
    m_blurShader->setUniformValue("ssaoInput", 0);
    m_blurShader->setUniformValue("texelSize", QVector2D(1.0f / m_bufferWidth, 1.0f / m_bufferHeight));

    m_quadVAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, 6);
    m_quadVAO.release();

    m_blurShader->release();
}

void SSAO::lightingPass()
{
    glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());
    glViewport(0, 0, static_cast<int>(width() * devicePixelRatioF()), static_cast<int>(height() * devicePixelRatioF()));
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glClearColor(0.02f, 0.02f, 0.03f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    m_lightingShader->bind();

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_gPosition);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_gNormal);
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, m_gAlbedo);
    glActiveTexture(GL_TEXTURE3);
    glBindTexture(GL_TEXTURE_2D, m_ssaoBlurColorBuffer);
    glActiveTexture(GL_TEXTURE0);

    m_lightingShader->setUniformValue("gPosition", 0);
    m_lightingShader->setUniformValue("gNormal", 1);
    m_lightingShader->setUniformValue("gAlbedo", 2);
    m_lightingShader->setUniformValue("ssao", 3);
    m_lightingShader->setUniformValueArray("lightPositions", m_lightPositions.data(), static_cast<int>(m_lightPositions.size()));
    m_lightingShader->setUniformValueArray("lightColors", m_lightColors.data(), static_cast<int>(m_lightColors.size()));
    m_lightingShader->setUniformValue("lightCount", static_cast<int>(m_lightPositions.size()));
    m_lightingShader->setUniformValue("viewPos", m_camera.getCameraPos());
    m_lightingShader->setUniformValue("ambientStrength", m_ambientStrength);
    m_lightingShader->setUniformValue("intensity", m_lightIntensity);
    m_lightingShader->setUniformValue("aoStrength", m_aoStrength);
    m_lightingShader->setUniformValue("showAO", m_showAO);
    m_lightingShader->setUniformValue("gammaCorrect", m_gammaCorrect);

    m_quadVAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, 6);
    m_quadVAO.release();

    m_lightingShader->release();
}

void SSAO::drawLightBoxes(const QMatrix4x4 &projection, const QMatrix4x4 &view)
{
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    m_lightBoxShader->bind();
    m_lightBoxShader->setUniformValue("projection", projection);
    m_lightBoxShader->setUniformValue("view", view);

    m_lightVAO.bind();
    for (int i = 0; i < static_cast<int>(m_lightPositions.size()); ++i)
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

void SSAO::paintGL()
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
    ssaoPass(projection, view);
    blurPass();
    lightingPass();

    if (m_showLights)
    {
        drawLightBoxes(projection, view);
    }
}

bool SSAO::event(QEvent *e)
{
    m_camera.handle(e);
    return QWidget::event(e);
}

QWidget *SSAO::createControlPanel()
{
    m_sliders.clear();

    QWidget *panel = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(panel);

    QLabel *title = new QLabel(QStringLiteral("SSAO：用屏幕空间采样估算环境光遮蔽"), panel);
    title->setWordWrap(true);
    layout->addWidget(title);

    m_cb_show_ao = new QCheckBox(QStringLiteral("只看 AO 贴图"), panel);
    m_cb_show_ao->setChecked(m_showAO);
    layout->addWidget(m_cb_show_ao);
    connect(m_cb_show_ao, &QCheckBox::stateChanged, this, &SSAO::onShowAOChanged);

    m_cb_show_lights = new QCheckBox(QStringLiteral("显示光源"), panel);
    m_cb_show_lights->setChecked(m_showLights);
    layout->addWidget(m_cb_show_lights);
    connect(m_cb_show_lights, &QCheckBox::stateChanged, this, &SSAO::onShowLightsChanged);

    m_cb_gamma = new QCheckBox(QStringLiteral("伽马校正"), panel);
    m_cb_gamma->setChecked(m_gammaCorrect);
    layout->addWidget(m_cb_gamma);
    connect(m_cb_gamma, &QCheckBox::stateChanged, this, &SSAO::onGammaChanged);

    QStringList text;
    text << QStringLiteral("采样数:")
         << QStringLiteral("采样半径:")
         << QStringLiteral("深度偏移:")
         << QStringLiteral("环境光:")
         << QStringLiteral("AO 强度:");

    std::vector<float> values = {static_cast<float>(m_kernelSize), m_radius, m_bias, m_ambientStrength, m_aoStrength};
    std::vector<std::vector<double>> ranges = {{4, 64}, {0.05, 3}, {0, 0.2}, {0, 1}, {0, 1}};
    std::vector<double> steps = {1, 0.01, 0.001, 0.01, 0.01};

    for (int i = 0; i < text.size(); ++i)
    {
        SliderWithLabel *slider = new SliderWithLabel(text[i], ranges[i][0], ranges[i][1], steps[i], values[i], panel, -1, -1);
        layout->addWidget(slider);
        m_sliders.push_back(slider);
        connect(slider, SIGNAL(slider_valueChanged()), this, SLOT(onSliderValueChanged()));
    }

    m_infoLabel = new QLabel(panel);
    m_infoLabel->setWordWrap(true);
    m_infoLabel->setText(QStringLiteral("AO 只压暗环境光，不参与直接光照。\n采样半径越大、越容易糊出脏影；偏移太小会有自遮蔽。"));
    layout->addWidget(m_infoLabel);

    QSpacerItem *spacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);
    layout->addItem(spacer);

    return panel;
}

void SSAO::onSliderValueChanged()
{
    if (m_sliders.size() < 5)
    {
        return;
    }
    m_kernelSize = static_cast<int>(m_sliders[0]->getValue());
    m_radius = m_sliders[1]->getValue();
    m_bias = m_sliders[2]->getValue();
    m_ambientStrength = m_sliders[3]->getValue();
    m_aoStrength = m_sliders[4]->getValue();

    if (m_infoLabel)
    {
        m_infoLabel->setText(QStringLiteral("当前 %1 个采样点，半径 %2，偏移 %3。\nAO 只压暗环境光，不参与直接光照。")
                                 .arg(m_kernelSize)
                                 .arg(m_radius, 0, 'f', 2)
                                 .arg(m_bias, 0, 'f', 3));
    }

    update();
}

void SSAO::onShowAOChanged(int state)
{
    m_showAO = (state == Qt::Checked);
    update();
}

void SSAO::onShowLightsChanged(int state)
{
    m_showLights = (state == Qt::Checked);
    update();
}

void SSAO::onGammaChanged(int state)
{
    m_gammaCorrect = (state == Qt::Checked);
    update();
}
