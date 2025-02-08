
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
    ratio = devicePixelRatioF();
    m_camera.setYawAngle(90);
}

Bloom::~Bloom()
{
    makeCurrent();
    doneCurrent();
}
unsigned int Bloom::loadTexture(const QString &path, bool gammaCorrection)
{
    QImage image(path);
    if (image.isNull())
    {
        qDebug() << "Texture failed to load:" << path;
        return -1;
    }
    // 转换为标准OpenGL格式
    QImage::Format format;
    if (image.hasAlphaChannel())
    {
        format = QImage::Format_RGBA8888; // 或者使用 QImage::Format_RGBA8888
    }
    else
    {
        format = QImage::Format_RGB888;
    }

    // 转换为合适的格式
    image = image.convertToFormat(format);

    const bool hasAlpha = image.hasAlphaChannel();
    const int nrComponents = hasAlpha ? 4 : 3;
    qDebug() << "nrComponents " << nrComponents;
    // 创建纹理对象和配置纹理
    unsigned int textureID;
    glGenTextures(1, &textureID);
    GLenum internalFormat;
    GLenum dataFormat;
    auto texture = std::make_unique<QOpenGLTexture>(QOpenGLTexture::Target2D);
    if (nrComponents == 1)
    {
        internalFormat = dataFormat = GL_RED;
    }
    else if (nrComponents == 3)
    {
        internalFormat = gammaCorrection ? GL_SRGB : GL_RGB;
        dataFormat = GL_RGB;
    }
    else if (nrComponents == 4)
    {
        internalFormat = gammaCorrection ? GL_SRGB_ALPHA : GL_RGBA;
        dataFormat = GL_RGBA;
    }

    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, image.width(), image.height(), 0, dataFormat, GL_UNSIGNED_BYTE, image.bits());
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    qDebug() << "texture id :" << textureID;
    return textureID;
}

void Bloom::initializeGL()
{
    initializeOpenGLFunctions();

    // Enable depth testing
    glEnable(GL_DEPTH_TEST);
    m_shader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/06_HDR/lighting.vs",
                                            ":/Resources/shaders/05_Advanced_Lighting/06_HDR/lighting.fs");
    hdrShader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/06_HDR/hdr.vs",
                                             ":/Resources/shaders/05_Advanced_Lighting/06_HDR/hdr.fs");
    shaderLight = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/07_Bloom/bloom.vs",
                                               ":/Resources/shaders/05_Advanced_Lighting/07_Bloom/light_box.fs");
    glGenFramebuffers(1, &hdrFBO);
    // create floating point color buffer
    glGenTextures(1, &colorBuffer);
    glBindTexture(GL_TEXTURE_2D, colorBuffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, width() * ratio, height() * ratio, 0, GL_RGBA, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // create depth buffer (renderbuffer)
    glGenRenderbuffers(1, &rboDepth);
    glBindRenderbuffer(GL_RENDERBUFFER, rboDepth);
    glGenerateMipmap(GL_TEXTURE_2D);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, width() * ratio, height() * ratio);
    // attach buffers
    glBindFramebuffer(GL_FRAMEBUFFER, hdrFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colorBuffer, 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rboDepth);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "Framebuffer not complete!" << std::endl;
    glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());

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
    m_shader->bind();
    m_shader->setUniformValue("diffuseTexture", 0);
    // Load textures

    woodTexture = loadTexture(":/Resources/textures/wood.png", true);
    containerTexture = loadTexture(":/Resources/textures/container2.png", true);

    m_shader->release();
    hdrShader->bind();
    hdrShader->setUniformValue("hdrBuffer", 0);
    hdrShader->release();
}

void Bloom::resizeGL(int w, int h)
{
    // 调整视图大小
    if (colorBuffer != 0)
    {
        glBindTexture(GL_TEXTURE_2D, colorBuffer);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, width() * ratio, height() * ratio, 0, GL_RGBA, GL_FLOAT, NULL);
        // 重新绑定帧缓冲并设置 woodTexture 为附件
        glBindFramebuffer(GL_FRAMEBUFFER, hdrFBO);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colorBuffer, 0);
        glBindRenderbuffer(GL_RENDERBUFFER, rboDepth);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, width() * ratio, height() * ratio);
    }
}

void Bloom::paintGL()
{
    // 绘制OpenGL内容
    // Clear the screen
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // 1. render scene into floating point framebuffer
    // -----------------------------------------------
    glBindFramebuffer(GL_FRAMEBUFFER, hdrFBO);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    QMatrix4x4 projection;
    projection.perspective(m_camera.getFov(), width() * 1.0 / height(), 0.1f, 100.0f);
    QMatrix4x4 view = m_camera.getViewMatrix();

    m_shader->bind();
    m_shader->setUniformValue("projection", projection);
    m_shader->setUniformValue("view", view);

    // 绑定方法一
    glBindTexture(GL_TEXTURE_2D, woodTexture);

    // set lighting uniforms
    for (unsigned int i = 0; i < lightPositions.size(); i++)
    {
        std::string str = "lights[" + std::to_string(i) + "].Position";
        m_shader->setUniformValue(str.c_str(), lightPositions[i]);
        str = "lights[" + std::to_string(i) + "].Color";
        m_shader->setUniformValue(str.c_str(), lightColors[i]);
    }
    m_shader->setUniformValue("viewPos", m_camera.getCameraPos());
    // render tunnel

    QMatrix4x4 model;
    model.setToIdentity();
    model.translate(QVector3D(0.0f, -1.0f, 0.0));
    model.scale(12.5f, 0.5f, 12.5f);
    m_shader->setUniformValue("model", model);
    renderCube(m_shader);

    glBindTexture(GL_TEXTURE_2D, containerTexture);

    // then create multiple cubes as the scenery
    model.setToIdentity();
    model.translate(QVector3D(0.0f, 1.5f, 0.0));
    model.scale(0.5f);
    m_shader->setUniformValue("model", model);
    renderCube(m_shader);

    model.setToIdentity();
    model.translate(QVector3D(2.0f, 0.0f, 1.0));
    model.scale(0.5f);
    m_shader->setUniformValue("model", model);
    renderCube(m_shader);

    model.setToIdentity();
    model.translate(QVector3D(-1.0f, -1.0f, 2.0));
    model.rotate(60.0f, QVector3D(1.0, 0.0, 1.0));
    m_shader->setUniformValue("model", model);
    renderCube(m_shader);

    model.setToIdentity();
    model.translate(QVector3D(0.0f, 2.7f, 4.0));
    model.rotate(23.0f, QVector3D(1.0, 0.0, 1.0).normalized());
    model.scale(1.25);
    m_shader->setUniformValue("model", model);
    renderCube(m_shader);

    model.setToIdentity();
    model.translate(QVector3D(-2.0f, 1.0f, -3.0));
    model.rotate(124.0f, QVector3D(1.0, 0.0, 1.0).normalized());
    m_shader->setUniformValue("model", model);
    renderCube(m_shader);

    model.setToIdentity();
    model.translate(QVector3D(-3.0f, 0.0f, 0.0));
    model.scale(0.5f);
    m_shader->setUniformValue("model", model);
    renderCube(m_shader);
    m_shader->release();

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

    // 2. now render floating point color buffer to 2D quad and tonemap Bloom colors to default framebuffer's (clamped) color range
    // --------------------------------------------------------------------------------------------------------------------------
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    hdrShader->bind();
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, colorBuffer);
    hdrShader->setUniformValue("hdr", hdr);
    hdrShader->setUniformValue("exposure", exposure);
    renderQuad(hdrShader);

    std::cout << "hdr: " << (hdr ? "on" : "off") << "| exposure: " << exposure << std::endl;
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

    QCheckBox *cb_use_hdr = new QCheckBox("使用HDR", this);
    cb_use_hdr->setChecked(hdr);
    layout->addWidget(cb_use_hdr);
    connect(cb_use_hdr, &QCheckBox::stateChanged, this, [this, cb_use_hdr](int state)
            { this->hdr = (state == Qt::Checked);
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
