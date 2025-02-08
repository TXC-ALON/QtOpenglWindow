#include "Bloom.h"

Bloom::Bloom(QWidget *parent)
    : GLWidget(parent), m_camera(this)
{
    // Enable depth testing
    QSurfaceFormat format;
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    setFormat(format);
    scale = devicePixelRatioF();
    m_camera.setYawAngle(90);
}

Bloom::~Bloom()
{
    makeCurrent();
    woodTexture->destroy();
    doneCurrent();
}
std::unique_ptr<QOpenGLTexture> Bloom::loadTextureQt(const QString &path, bool gammaCorrection)
{
    QImage image(path);
    if (image.isNull())
    {
        qDebug() << "Texture failed to load:" << path;
        return nullptr;
    }

    // 转换为标准OpenGL格式
    // image = image.convertToFormat(QImage::Format_RGB888);
    const bool hasAlpha = image.hasAlphaChannel();
    const int nrComponents = hasAlpha ? 4 : 3;

    // 确定纹理格式
    GLenum internalFormat;
    GLenum dataFormat;

    switch (nrComponents)
    {
    case 1:
        internalFormat = dataFormat = GL_RED;
        break;
    case 3:
        internalFormat = gammaCorrection ? GL_SRGB : GL_RGB;
        dataFormat = GL_RGB;
        break;
    case 4:
        internalFormat = gammaCorrection ? GL_SRGB_ALPHA : GL_RGBA;
        dataFormat = GL_RGBA;
        break;
    default:
    {
        qDebug() << "Unsupported texture format:" << path;
        return nullptr;
    }
    }

    // 创建纹理对象
    auto texture = std::make_unique<QOpenGLTexture>(QOpenGLTexture::Target2D);
    glBindTexture(GL_TEXTURE_2D, texture->textureId());
    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, image.width(), image.height(), 0, dataFormat, GL_UNSIGNED_BYTE, image.bits());
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    return texture;
}

void Bloom::initializeGL()
{
    int SCR_WIDTH = width() * scale;
    int SCR_HEIGHT = height() * scale;
    initializeOpenGLFunctions();

    // Enable depth testing
    glEnable(GL_DEPTH_TEST);
    shader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/07_Bloom/bloom.vs",
                                          ":/Resources/shaders/05_Advanced_Lighting/07_Bloom/bloom.fs");
    shaderLight = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/07_Bloom/bloom.vs",
                                               ":/Resources/shaders/05_Advanced_Lighting/07_Bloom/light_box.fs");
    shaderBlur = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/07_Bloom/blur.vs",
                                              ":/Resources/shaders/05_Advanced_Lighting/07_Bloom/blur.fs");
    shaderBloomFinal = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/07_Bloom/bloom_final.vs",
                                                    ":/Resources/shaders/05_Advanced_Lighting/07_Bloom/bloom_final.fs");
    // configure (floating point) framebuffers
    glGenFramebuffers(1, &hdrFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, hdrFBO);

    // create 2 floating point color buffers (1 for normal rendering, other for brightness threshold values)
    glGenTextures(2, colorBuffers);
    for (unsigned int i = 0; i < 2; i++)
    {
        glBindTexture(GL_TEXTURE_2D, colorBuffers[i]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, SCR_WIDTH, SCR_HEIGHT, 0, GL_RGBA, GL_FLOAT, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); // we clamp to the edge as the blur filter would otherwise sample repeated texture values!
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        // attach texture to framebuffer
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + i, GL_TEXTURE_2D, colorBuffers[i], 0);
    }

    // create and attach depth buffer (renderbuffer)
    glGenRenderbuffers(1, &rboDepth);
    glBindRenderbuffer(GL_RENDERBUFFER, rboDepth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, SCR_WIDTH, SCR_HEIGHT);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rboDepth);
    // tell OpenGL which color attachments we'll use (of this framebuffer) for rendering
    unsigned int attachments[2] = {GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1};
    glDrawBuffers(2, attachments);
    // finally check if framebuffer is complete
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        qDebug() << "Framebuffer not complete!";
    glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());

    // ping-pong-framebuffer for blurring
    glGenFramebuffers(2, pingpongFBO);
    glGenTextures(2, pingpongColorbuffers);
    for (unsigned int i = 0; i < 2; i++)
    {
        glBindFramebuffer(GL_FRAMEBUFFER, pingpongFBO[i]);
        glBindTexture(GL_TEXTURE_2D, pingpongColorbuffers[i]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, SCR_WIDTH, SCR_HEIGHT, 0, GL_RGBA, GL_FLOAT, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); // we clamp to the edge as the blur filter would otherwise sample repeated texture values!
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, pingpongColorbuffers[i], 0);
        // also check if framebuffers are complete (no need for depth buffer)
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
            qDebug() << "Framebuffer not complete!";
    }

    shader->bind();
    for (unsigned int i = 0; i < lightPositions.size(); i++)
    {
        std::string str = "lights[" + std::to_string(i) + "].Position";
        shader->setUniformValue(str.c_str(), lightPositions[i]);
        str = "lights[" + std::to_string(i) + "].Color";
        shader->setUniformValue(str.c_str(), lightColors[i]);
    }
    shader->release();

    // positions
    lightPositions.push_back(QVector3D(0.0f, 0.5f, 1.5f));
    lightPositions.push_back(QVector3D(-4.0f, 0.5f, -3.0f));
    lightPositions.push_back(QVector3D(3.0f, 0.5f, 1.0f));
    lightPositions.push_back(QVector3D(-0.8f, 2.4f, -1.0f));
    // colors
    lightColors.push_back(QVector3D(5.0f, 5.0f, 5.0f));
    lightColors.push_back(QVector3D(10.0f, 0.0f, 0.0f));
    lightColors.push_back(QVector3D(0.0f, 0.0f, 15.0f));
    lightColors.push_back(QVector3D(0.0f, 5.0f, 0.0f));

    // Shader configuration

    // // Load textures
    // QImage wood = QImage(":/Resources/textures/wood.png").convertToFormat(QImage::Format_RGB888);
    // woodTexture = std::make_unique<QOpenGLTexture>(QOpenGLTexture::Target2D);
    // glBindTexture(GL_TEXTURE_2D, woodTexture->textureId());
    // glTexImage2D(GL_TEXTURE_2D, 0, GL_SRGB, wood.width(), wood.height(),
    //              0, GL_RGB, GL_UNSIGNED_BYTE, wood.bits());
    // glGenerateMipmap(GL_TEXTURE_2D);

    // QImage container2 = QImage(":/Resources/textures/container2.png").convertToFormat(QImage::Format_RGB888);
    // containerTexture = std::make_unique<QOpenGLTexture>(QOpenGLTexture::Target2D);
    // glBindTexture(GL_TEXTURE_2D, containerTexture->textureId());
    // glTexImage2D(GL_TEXTURE_2D, 0, GL_SRGB, container2.width(), container2.height(),
    //              0, GL_RGB, GL_UNSIGNED_BYTE, container2.bits());
    // glGenerateMipmap(GL_TEXTURE_2D);

    // QImage wood = QImage(":/Resources/textures/wood.png").convertToFormat(QImage::Format_RGB888);
    // woodTexture = std::make_unique<QOpenGLTexture>(QOpenGLTexture::Target2D);
    // glBindTexture(GL_TEXTURE_2D, woodTexture->textureId());
    // glTexImage2D(GL_TEXTURE_2D, 0, GL_SRGB, wood.width(), wood.height(), 0, GL_RGB, GL_UNSIGNED_BYTE, wood.bits());
    // glGenerateMipmap(GL_TEXTURE_2D);

    // QImage wall = QImage(":/Resources/textures/wood.png").convertToFormat(QImage::Format_RGB888);
    // woodTexture = std::make_unique<QOpenGLTexture>(QOpenGLTexture::Target2D);
    // glBindTexture(GL_TEXTURE_2D, woodTexture->textureId());
    // glTexImage2D(GL_TEXTURE_2D, 0, GL_SRGB, wall.width(), wall.height(),
    //              0, GL_RGB, GL_UNSIGNED_BYTE, wall.bits());
    // glGenerateMipmap(GL_TEXTURE_2D);
    woodTexture = loadTextureQt(":/Resources/textures/wood.png", true);
    qDebug() << "init Wood texture " << woodTexture->textureId();

    shader->bind();
    shader->setUniformValue("diffuseTexture", 0);
    shader->release();
    shaderBlur->bind();
    shaderBlur->setUniformValue("image", 0);
    shaderBlur->release();
    shaderBloomFinal->bind();
    shaderBloomFinal->setUniformValue("scene", 0);
    shaderBloomFinal->setUniformValue("bloomBlur", 1);
    shaderBloomFinal->release();
}

void Bloom::resizeGL(int w, int h)
{
    // 调整视图大小
    for (unsigned int i = 0; i < 2; i++)
    {
        glBindTexture(GL_TEXTURE_2D, colorBuffers[i]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, w * scale, h * scale, 0, GL_RGBA, GL_FLOAT, NULL);
    }

    for (unsigned int i = 0; i < 2; i++)
    {
        glBindTexture(GL_TEXTURE_2D, pingpongColorbuffers[i]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, w * scale, h * scale, 0, GL_RGBA, GL_FLOAT, NULL);
    }

    glBindRenderbuffer(GL_RENDERBUFFER, rboDepth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, w * scale, h * scale);
}

void Bloom::paintGL()
{
    // 绘制OpenGL内容
    QMatrix4x4 projection;
    projection.perspective(m_camera.getFov(), width() * 1.0 / height(), 0.1f, 100.0f);
    QMatrix4x4 view = m_camera.getViewMatrix();
    // Clear the screen
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // 1. render scene into floating point framebuffer
    // -----------------------------------------------
    glBindFramebuffer(GL_FRAMEBUFFER, hdrFBO);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    shader->bind();
    shader->setUniformValue("projection", projection);
    shader->setUniformValue("view", view);
    shader->setUniformValue("viewPos", m_camera.getCameraPos());

    // 绘制物体
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, woodTexture->textureId());

    QMatrix4x4 model;

    model.setToIdentity();
    model.translate(QVector3D(0.0f, -1.0f, 0.0));
    model.scale(12.5f, 0.5f, 12.5f);
    shader->setUniformValue("model", model);
    renderCube(shader);
    // then create multiple cubes as the scenery
    model.setToIdentity();
    model.translate(QVector3D(0.0f, 1.5f, 0.0));
    model.scale(0.5f);
    shader->setUniformValue("model", model);
    renderCube(shader);

    model.setToIdentity();
    model.translate(QVector3D(2.0f, 0.0f, 1.0));
    model.scale(0.5f);
    shader->setUniformValue("model", model);
    renderCube(shader);

    model.setToIdentity();
    model.translate(QVector3D(-1.0f, -1.0f, 2.0));
    model.rotate(60.0f, QVector3D(1.0, 0.0, 1.0));
    shader->setUniformValue("model", model);
    renderCube(shader);

    model.setToIdentity();
    model.translate(QVector3D(0.0f, 2.7f, 4.0));
    model.rotate(23.0f, QVector3D(1.0, 0.0, 1.0).normalized());
    model.scale(1.25);
    shader->setUniformValue("model", model);
    renderCube(shader);

    model.setToIdentity();
    model.translate(QVector3D(-2.0f, 1.0f, -3.0));
    model.rotate(124.0f, QVector3D(1.0, 0.0, 1.0).normalized());
    shader->setUniformValue("model", model);
    renderCube(shader);

    model.setToIdentity();
    model.translate(QVector3D(-3.0f, 0.0f, 0.0));
    model.scale(0.5f);
    shader->setUniformValue("model", model);
    renderCube(shader);
    shader->release();

    shaderLight->bind();
    shaderLight->setUniformValue("projection", projection);
    shaderLight->setUniformValue("view", view);
    for (unsigned int i = 0; i < lightPositions.size(); i++)
    {
        model.setToIdentity();
        model.translate(QVector3D(lightPositions[i]));
        model.scale(0.25f);
        shaderLight->setUniformValue("model", model);
        shaderLight->setUniformValue("lightColor", lightColors[i]);
        renderCube(shaderLight);
    }
    shaderLight->release();
    glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());

    // 2. blur bright fragments with two-pass Gaussian Blur
    // --------------------------------------------------
    bool horizontal = true, first_iteration = true;
    unsigned int amount = 10;
    shaderBlur->bind();
    for (unsigned int i = 0; i < amount; i++)
    {
        glBindFramebuffer(GL_FRAMEBUFFER, pingpongFBO[horizontal]);
        shaderBlur->setUniformValue("horizontal", horizontal);
        glBindTexture(GL_TEXTURE_2D, first_iteration ? colorBuffers[1] : pingpongColorbuffers[!horizontal]); // bind texture of other framebuffer (or scene if first iteration)
        renderQuad(shaderBlur);
        horizontal = !horizontal;
        if (first_iteration)
            first_iteration = false;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());
    shaderBlur->release();

    // 3. now render floating point color buffer to 2D quad and tonemap HDR colors to default framebuffer's (clamped) color range
    // --------------------------------------------------------------------------------------------------------------------------
    shaderBloomFinal->bind();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, colorBuffers[0]);
    shaderBloomFinal->setUniformValue("bloomBlur", 1);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, pingpongColorbuffers[!horizontal]);
    shaderBloomFinal->setUniformValue("bloom", m_Bloom);
    // qDebug()<<m_Bloom;
    shaderBloomFinal->setUniformValue("exposure", exposure);
    renderQuad(shaderBloomFinal);
    shaderBloomFinal->release();
}

bool Bloom::event(QEvent *e)
{
    // 事件处理
    m_camera.handle(e);
    return QWidget::event(e);
}

QWidget *Bloom::createControlPanel()
{
    // 创建控制面板
    QWidget *panel = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(panel);

    QCheckBox *cb_use_bloom = new QCheckBox("使用Bloom", this);
    cb_use_bloom->setChecked(m_Bloom);
    layout->addWidget(cb_use_bloom);
    connect(cb_use_bloom, &QCheckBox::stateChanged, this, [this, cb_use_bloom](int state)
            { this->m_Bloom = (state == Qt::Checked);
            update(); });

    QStringList text;
    text << "exposure:";
    std::vector<float> default_value = {exposure};
    std::vector<std::vector<double>> range = {{0, 10}};
    // 可以尝试一下别的范围值 std::vector<std::vector<double>> range = {{-10, 10}};
    std::vector<double> steps = {0.001};
    for (int i = 0; i < text.size(); ++i)
    {
        m_sliders.push_back(new SliderWithLabel(text[i], range[i][0], range[i][1], steps[i], default_value[i], this, -1, 3));
        layout->addWidget(m_sliders[i]);
        connect(m_sliders[i], SIGNAL(slider_valueChanged()), this, SLOT(onSliderValueChanged()));
    }

    QSpacerItem *verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
    layout->addItem(verticalSpacer);
    return panel;
}
void Bloom::onSliderValueChanged()
{
    exposure = m_sliders[0]->getValue();
    update();
}
void Bloom::renderCube(std::unique_ptr<ShaderUtil> &_shader)
{
    if (!cubeVAO.isCreated())
    {
        float vertices[] = {
            // Back face
            -1.0f, -1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
            1.0f, 1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
            1.0f, -1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
            1.0f, 1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
            -1.0f, -1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
            -1.0f, 1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
            // Front face
            -1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
            1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
            1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
            1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
            -1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
            -1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
            // Left face
            -1.0f, 1.0f, 1.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
            -1.0f, 1.0f, -1.0f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
            -1.0f, -1.0f, -1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
            -1.0f, -1.0f, -1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
            -1.0f, -1.0f, 1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
            -1.0f, 1.0f, 1.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
            // Right face
            1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
            1.0f, -1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
            1.0f, 1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
            1.0f, -1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
            1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
            1.0f, -1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
            // Bottom face
            -1.0f, -1.0f, -1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
            1.0f, -1.0f, -1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f,
            1.0f, -1.0f, 1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
            1.0f, -1.0f, 1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
            -1.0f, -1.0f, 1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
            -1.0f, -1.0f, -1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
            // Top face
            -1.0f, 1.0f, -1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
            1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
            1.0f, 1.0f, -1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
            1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
            -1.0f, 1.0f, -1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
            -1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f};

        cubeVAO.create();
        cubeVAO.bind();
        cubeVBO.create();
        cubeVBO.bind();
        cubeVBO.allocate(vertices, sizeof(vertices));

        _shader->enableAttributeArray(0);
        _shader->setAttributeBuffer(0, GL_FLOAT, 0, 3, 8 * sizeof(float));
        _shader->enableAttributeArray(1);
        _shader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 3, 8 * sizeof(float));
        _shader->enableAttributeArray(2);
        _shader->setAttributeBuffer(2, GL_FLOAT, 6 * sizeof(float), 2, 8 * sizeof(float));

        cubeVAO.release();
    }

    cubeVAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, 36);
    cubeVAO.release();
}

void Bloom::renderQuad(std::unique_ptr<ShaderUtil> &_shader)
{
    if (!quadVAO.isCreated())
    {
        float quadVertices[] = {
            // positions        // texture Coords
            -1.0f, 1.0f, 0.0f, 0.0f, 1.0f,
            -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
            1.0f, 1.0f, 0.0f, 1.0f, 1.0f,
            1.0f, -1.0f, 0.0f, 1.0f, 0.0f};

        quadVAO.create();
        quadVAO.bind();
        quadVBO.create();
        quadVBO.bind();
        quadVBO.allocate(quadVertices, sizeof(quadVertices));

        _shader->enableAttributeArray(0);
        _shader->setAttributeBuffer(0, GL_FLOAT, 0, 3, 5 * sizeof(float));
        _shader->enableAttributeArray(1);
        _shader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 2, 5 * sizeof(float));

        quadVAO.release();
    }

    quadVAO.bind();
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    quadVAO.release();
}
