#include "Deferred_shading.h"
#include "GeometryUtil.h"

#include <QImage>
#include <QVBoxLayout>
#include <algorithm>
#include <cmath>
#include <iostream>

Deferred_shading::Deferred_shading(QWidget *parent)
    : GLWidget(parent),
      m_camera(this)
{
    // 相机抬高一点，方便俯视整个场景（yaw = -90 时朝 -z 看，才对着场景）
    m_camera.setCameraPos(QVector3D(0.0f, 3.2f, 9.5f));
    m_camera.setYawAngle(-90.0f);
    m_camera.setPitchAngle(-14.0f);

    // 地面 + 若干箱子，全部复用同一个立方体网格
    m_objects.push_back({QVector3D(0.0f, -0.05f, 0.0f), QVector3D(14.0f, 0.1f, 14.0f), 0.0f});
    m_objects.push_back({QVector3D(-2.2f, 0.5f, 0.4f), QVector3D(1.0f, 1.0f, 1.0f), 12.0f});
    m_objects.push_back({QVector3D(-0.2f, 0.75f, -1.6f), QVector3D(1.5f, 1.5f, 1.5f), -8.0f});
    m_objects.push_back({QVector3D(2.1f, 0.5f, 0.8f), QVector3D(1.0f, 1.0f, 1.0f), 25.0f});
    m_objects.push_back({QVector3D(2.9f, 1.5f, -1.9f), QVector3D(0.6f, 3.0f, 0.6f), 0.0f});
    m_objects.push_back({QVector3D(-3.4f, 1.2f, -2.6f), QVector3D(0.7f, 2.4f, 0.7f), 0.0f});

    createLights();
}

Deferred_shading::~Deferred_shading()
{
    makeCurrent();

    destroyGBuffer();

    m_cubeVBO.destroy();
    m_cubeVAO.destroy();
    m_quadVBO.destroy();
    m_quadVAO.destroy();
    m_lightVBO.destroy();
    m_lightVAO.destroy();

    m_diffuseMap.reset();
    m_gBufferShader.reset();
    m_lightingShader.reset();
    m_lightBoxShader.reset();

    doneCurrent();
}

void Deferred_shading::initializeGL()
{
    initializeOpenGLFunctions();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    m_gBufferShader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/08_Deferred/g_buffer.vs",
                                                   ":/Resources/shaders/05_Advanced_Lighting/08_Deferred/g_buffer.fs");
    m_lightingShader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/08_Deferred/deferred_lighting.vs",
                                                    ":/Resources/shaders/05_Advanced_Lighting/08_Deferred/deferred_lighting.fs");
    m_lightBoxShader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/08_Deferred/light_box.vs",
                                                    ":/Resources/shaders/05_Advanced_Lighting/08_Deferred/light_box.fs");

    m_diffuseMap = std::make_unique<QOpenGLTexture>(QImage(":/Resources/textures/container2.png").mirrored());
    m_diffuseMap->setWrapMode(QOpenGLTexture::Repeat);
    m_diffuseMap->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
    m_diffuseMap->setMagnificationFilter(QOpenGLTexture::Linear);

    createMeshes();
    createGBuffer();
}

void Deferred_shading::createMeshes()
{
    // 带 UV 的立方体（几何 pass 要用 UV 采样反射率）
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

        m_lightingShader->bind();
        m_lightingShader->enableAttributeArray(0);
        m_lightingShader->setAttributeBuffer(0, GL_FLOAT, 0, 3, 5 * sizeof(float));
        m_lightingShader->enableAttributeArray(1);
        m_lightingShader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 2, 5 * sizeof(float));

        m_quadVAO.release();
    }

    // 光源立方体：只要位置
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

void Deferred_shading::createLights()
{
    m_lightPositions.clear();
    m_lightColors.clear();

    const int nx = 4;
    const int ny = 2;
    const int nz = 4;
    const int total = nx * ny * nz; // 32 个点光源，正好是着色器数组的上限

    for (int i = 0; i < total; ++i)
    {
        const int ix = i % nx;
        const int iy = (i / nx) % ny;
        const int iz = i / (nx * ny);

        m_lightPositions.push_back(QVector3D((ix - 1.5f) * 2.1f,
                                             0.9f + iy * 1.2f,
                                             (iz - 1.5f) * 2.1f - 1.0f));

        // 固定的“伪随机”配色，保证每次运行画面一致
        const float r = 0.45f + 0.55f * std::fabs(std::sin(i * 0.73f));
        const float g = 0.45f + 0.55f * std::fabs(std::sin(i * 1.31f + 1.0f));
        const float b = 0.45f + 0.55f * std::fabs(std::sin(i * 2.07f + 2.0f));
        m_lightColors.push_back(QVector3D(r, g, b));
    }
}

void Deferred_shading::createGBuffer()
{
    destroyGBuffer();

    m_gBufferWidth = std::max(1, static_cast<int>(width() * devicePixelRatioF()));
    m_gBufferHeight = std::max(1, static_cast<int>(height() * devicePixelRatioF()));

    glGenFramebuffers(1, &m_gBufferFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, m_gBufferFBO);

    // 世界坐标（RGB16F 存不下负值？可以，浮点纹理本身有符号）
    glGenTextures(1, &m_gPosition);
    glBindTexture(GL_TEXTURE_2D, m_gPosition);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, m_gBufferWidth, m_gBufferHeight, 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_gPosition, 0);

    // 法线
    glGenTextures(1, &m_gNormal);
    glBindTexture(GL_TEXTURE_2D, m_gNormal);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, m_gBufferWidth, m_gBufferHeight, 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, m_gNormal, 0);

    // 反射率 + 高光强度
    glGenTextures(1, &m_gAlbedoSpec);
    glBindTexture(GL_TEXTURE_2D, m_gAlbedoSpec);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_gBufferWidth, m_gBufferHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D, m_gAlbedoSpec, 0);

    const GLenum attachments[3] = {GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1, GL_COLOR_ATTACHMENT2};
    glDrawBuffers(3, attachments);

    // 深度
    glGenRenderbuffers(1, &m_rboDepth);
    glBindRenderbuffer(GL_RENDERBUFFER, m_rboDepth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, m_gBufferWidth, m_gBufferHeight);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_rboDepth);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        std::cout << "[dbg] G-Buffer 不完整 0x" << std::hex << glCheckFramebufferStatus(GL_FRAMEBUFFER) << std::dec << std::endl;
    }

    glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());
}

void Deferred_shading::destroyGBuffer()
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

void Deferred_shading::resizeGL(int w, int h)
{
    Q_UNUSED(w);
    Q_UNUSED(h);
    if (m_gBufferFBO != 0)
    {
        createGBuffer();
    }
}

void Deferred_shading::geometryPass(const QMatrix4x4 &projection, const QMatrix4x4 &view)
{
    glBindFramebuffer(GL_FRAMEBUFFER, m_gBufferFBO);
    glViewport(0, 0, m_gBufferWidth, m_gBufferHeight);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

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

    glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());
}

void Deferred_shading::lightingPass(const QMatrix4x4 &projection, const QMatrix4x4 &view){
    Q_UNUSED(projection);
    Q_UNUSED(view);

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
    glBindTexture(GL_TEXTURE_2D, m_gAlbedoSpec);
    glActiveTexture(GL_TEXTURE0);

    m_lightingShader->setUniformValue("gPosition", 0);
    m_lightingShader->setUniformValue("gNormal", 1);
    m_lightingShader->setUniformValue("gAlbedoSpec", 2);
    m_lightingShader->setUniformValue("viewPos", m_camera.getCameraPos());
    m_lightingShader->setUniformValue("intensity", m_lightIntensity);
    m_lightingShader->setUniformValue("ambientStrength", m_ambientStrength);
    m_lightingShader->setUniformValue("lightCount", std::min<int>(m_lightCount, static_cast<int>(m_lightPositions.size())));
    m_lightingShader->setUniformValue("gammaCorrect", m_gammaCorrect);
    m_lightingShader->setUniformValueArray("lightPositions", m_lightPositions.data(),
                                           static_cast<int>(m_lightPositions.size()));
    m_lightingShader->setUniformValueArray("lightColors", m_lightColors.data(),
                                           static_cast<int>(m_lightColors.size()));

    drawQuad();

    m_lightingShader->release();
}

void Deferred_shading::drawQuad()
{
    m_quadVAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, 6);
    m_quadVAO.release();
}

void Deferred_shading::drawLightBoxes(const QMatrix4x4 &projection, const QMatrix4x4 &view)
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

void Deferred_shading::paintGL()
{
    const int expectedW = std::max(1, static_cast<int>(width() * devicePixelRatioF()));
    const int expectedH = std::max(1, static_cast<int>(height() * devicePixelRatioF()));
    if (m_gBufferFBO == 0 || expectedW != m_gBufferWidth || expectedH != m_gBufferHeight)
    {
        createGBuffer();
    }

    QMatrix4x4 projection;
    projection.perspective(m_camera.getFov(), static_cast<float>(width()) / static_cast<float>(std::max(1, height())), 0.1f, 100.0f);
    QMatrix4x4 view = m_camera.getViewMatrix();

    geometryPass(projection, view);
    lightingPass(projection, view);

    if (m_showLights)
    {
        drawLightBoxes(projection, view);
    }

}

bool Deferred_shading::event(QEvent *e)
{
    m_camera.handle(e);
    return QWidget::event(e);
}

QWidget *Deferred_shading::createControlPanel()
{
    m_sliders.clear();

    QWidget *panel = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(panel);

    QLabel *title = new QLabel(QStringLiteral("延迟着色：先写 G-Buffer，再逐光源算光照"), panel);
    title->setWordWrap(true);
    layout->addWidget(title);

    m_cb_show_lights = new QCheckBox(QStringLiteral("显示光源"), panel);
    m_cb_show_lights->setChecked(m_showLights);
    layout->addWidget(m_cb_show_lights);
    connect(m_cb_show_lights, &QCheckBox::stateChanged, this, &Deferred_shading::onShowLightsChanged);

    m_cb_gamma = new QCheckBox(QStringLiteral("伽马校正"), panel);
    m_cb_gamma->setChecked(m_gammaCorrect);
    layout->addWidget(m_cb_gamma);
    connect(m_cb_gamma, &QCheckBox::stateChanged, this, &Deferred_shading::onGammaChanged);

    QStringList text;
    text << QStringLiteral("光源数量:")
         << QStringLiteral("光源强度:")
         << QStringLiteral("环境光:")
         << QStringLiteral("高光强度:");

    std::vector<float> values = {static_cast<float>(m_lightCount), m_lightIntensity, m_ambientStrength, m_specularStrength};
    std::vector<std::vector<double>> ranges = {{1, 32}, {0, 3}, {0, 0.5}, {0, 2}};
    std::vector<double> steps = {1, 0.01, 0.001, 0.01};

    for (int i = 0; i < text.size(); ++i)
    {
        SliderWithLabel *slider = new SliderWithLabel(text[i], ranges[i][0], ranges[i][1], steps[i], values[i], panel, -1, 3);
        layout->addWidget(slider);
        m_sliders.push_back(slider);
        connect(slider, SIGNAL(slider_valueChanged()), this, SLOT(onSliderValueChanged()));
    }

    m_infoLabel = new QLabel(panel);
    m_infoLabel->setWordWrap(true);
    m_infoLabel->setText(QStringLiteral("G-Buffer：位置 / 法线 / 反射率 三张附件\n光源上限 32 个，光照 pass 只有一次全屏绘制"));
    layout->addWidget(m_infoLabel);

    QSpacerItem *spacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);
    layout->addItem(spacer);

    return panel;
}

void Deferred_shading::onSliderValueChanged()
{
    if (m_sliders.size() < 4)
    {
        return;
    }
    m_lightCount = static_cast<int>(m_sliders[0]->getValue());
    m_lightIntensity = m_sliders[1]->getValue();
    m_ambientStrength = m_sliders[2]->getValue();
    m_specularStrength = m_sliders[3]->getValue();

    if (m_infoLabel)
    {
        m_infoLabel->setText(QStringLiteral("G-Buffer：位置 / 法线 / 反射率 三张附件\n当前光源 %1 个，光照 pass 只有一次全屏绘制")
                                 .arg(m_lightCount));
    }

    update();
}

void Deferred_shading::onShowLightsChanged(int state)
{
    m_showLights = (state == Qt::Checked);
    update();
}

void Deferred_shading::onGammaChanged(int state)
{
    m_gammaCorrect = (state == Qt::Checked);
    update();
}
