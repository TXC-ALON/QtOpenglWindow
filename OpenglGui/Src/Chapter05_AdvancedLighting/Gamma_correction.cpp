
#include "Gamma_correction.h"

Gamma_correction::Gamma_correction(QWidget *parent)
    : GLWidget(parent),
      m_camera(this)
{
}
Gamma_correction::~Gamma_correction()
{
    makeCurrent();

    m_texture->destroy();

    doneCurrent();
}

void Gamma_correction::initializeGL()
{
    if (!context())
    {
        qCritical() << "Cant't get OpenGL contex";
        close();
        return;
    }
    initializeOpenGLFunctions();

    glEnable(GL_DEPTH_TEST);

    // shader初始化
    {
        m_shader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/02_gamma_correction/gamma_correction.vs",
                                                ":/Resources/shaders/05_Advanced_Lighting/02_gamma_correction/gamma_correction.fs");
    }
    //
    {
        float planeVertices[] = {
            // positions            // normals         // texcoords
            10.0f, -0.5f, 10.0f, 0.0f, 1.0f, 0.0f, 10.0f, 0.0f,
            -10.0f, -0.5f, 10.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
            -10.0f, -0.5f, -10.0f, 0.0f, 1.0f, 0.0f, 0.0f, 10.0f,

            10.0f, -0.5f, 10.0f, 0.0f, 1.0f, 0.0f, 10.0f, 0.0f,
            -10.0f, -0.5f, -10.0f, 0.0f, 1.0f, 0.0f, 0.0f, 10.0f,
            10.0f, -0.5f, -10.0f, 0.0f, 1.0f, 0.0f, 10.0f, 10.0f};
        m_planeVAO.create();
        m_planeVAO.bind();
        m_planeVBO.create();
        m_planeVBO.bind();
        m_planeVBO.allocate(planeVertices, sizeof(planeVertices));
        m_shader->enableAttributeArray(0);
        m_shader->setAttributeBuffer(0, GL_FLOAT, 0, 3, sizeof(GLfloat) * 8);
        m_shader->enableAttributeArray(1);
        m_shader->setAttributeBuffer(1, GL_FLOAT, sizeof(GLfloat) * 3, 3, sizeof(GLfloat) * 8);
        m_shader->enableAttributeArray(2);
        m_shader->setAttributeBuffer(2, GL_FLOAT, sizeof(GLfloat) * 6, 2, sizeof(GLfloat) * 8);
    }
    // texture
    {
        m_originalImage = QImage(":/Resources/textures/wood.png").mirrored();
        m_texture = std::make_unique<QOpenGLTexture>(QImage(":/Resources/textures/wood.png").mirrored());
        m_texture_gamma_fixed = loadTexture(m_originalImage, gamma_value);
        m_shader->bind();
        m_shader->setUniformValue("texture1", 0);
    }
    // lighting info
    // -------------
    m_pointLightPositions = {
        QVector3D(-3.0f, 0.0f, 0.0f),
        QVector3D(-1.0f, 0.0f, 0.0f),
        QVector3D(1.0f, 0.0f, 0.0f),
        QVector3D(3.0f, 0.0f, 0.0f)};

    m_pointLightColors = {
        QVector3D(0.25f, 0.25f, 0.25f),
        QVector3D(0.50f, 0.50f, 0.50f),
        QVector3D(0.75f, 0.75f, 0.75f),
        QVector3D(1.00f, 1.00f, 1.00f)};
    // 相机类初始化
    m_camera.init();
}

void Gamma_correction::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}
void Gamma_correction::paintGL()
{
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    m_shader->bind();
    QMatrix4x4 projection;
    projection.perspective(m_camera.getFov(), width() * 1.0 / height(), 0.1f, 100.0f);
    QMatrix4x4 view = m_camera.getViewMatrix();
    m_shader->setUniformValue("projection", projection);
    m_shader->setUniformValue("view", view);
    // light
    m_shader->setUniformValue("viewPos", m_camera.getCameraPos());
    // m_shader->setUniformValue("lightPos", QVector3D(0.0, 0.0, 0.0));
    // m_shader->setUniformValue("lightColors", QVector3D(1.0, 1.0, 1.0));
    m_shader->setUniformValueArray("lightPositions", &m_pointLightPositions[0], 4);
    m_shader->setUniformValueArray("lightColors", &m_pointLightColors[0], 4);
    m_shader->setUniformValue("gamma", m_gamma);
    m_shader->setUniformValue("gamma_value", gamma_value);
    m_shader->setUniformValue("gamma_srgb", m_gamma_srgb);
    m_shader->setUniformValue("gamma_srgb_fix", m_gamma_srgb_fix);

    // floor
    m_planeVAO.bind();
    if (m_gamma)
    {
        if (!m_gamma_srgb)
        {
            m_texture_gamma_fixed = loadTexture(m_originalImage, gamma_value);
        }
        else
        {
            m_texture_gamma_fixed = loadTexture_SRB(m_originalImage);
        }
        m_texture_gamma_fixed->bind();
        glDrawArrays(GL_TRIANGLES, 0, 6);
        m_texture_gamma_fixed->release();
    }
    else
    {
        m_texture->bind();
        glDrawArrays(GL_TRIANGLES, 0, 6);
        m_texture->release();
    }

    m_planeVAO.release();
    m_shader->release();
}

bool Gamma_correction::event(QEvent *e)
{
    m_camera.handle(e);
    return QWidget::event(e);
}
QWidget *Gamma_correction::createControlPanel()
{
    QWidget *panel = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(panel);
    QCheckBox *cb_gamma = new QCheckBox("Gamma", this);
    cb_gamma->setChecked(false);
    layout->addWidget(cb_gamma);
    QCheckBox *cb_gamma_srgb = new QCheckBox("Gamma_SRGB", this);
    cb_gamma_srgb->setChecked(false);
    layout->addWidget(cb_gamma_srgb);

    QCheckBox *cb_gamma_srgb_fixed = new QCheckBox("Gamma_SRGB_Fixed", this);
    cb_gamma_srgb_fixed->setChecked(false);
    layout->addWidget(cb_gamma_srgb_fixed);

    QStringList text;
    text << "gamma_value";
    std::vector<float> default_value = {gamma_value};
    std::vector<std::vector<int>> range = {{0, 10}};
    std::vector<double> steps = {0.1};
    for (int i = 0; i < text.size(); ++i)
    {
        m_sliders.push_back(new SliderWithLabel(text[i], range[i][0], range[i][1], steps[i], default_value[i], this));
        layout->addWidget(m_sliders[i]);
        connect(m_sliders[i], SIGNAL(slider_valueChanged()), this, SLOT(onSliderValueChanged()));
    }
    m_sliders[0]->setEnabled(false);
    QSpacerItem *verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
    layout->addItem(verticalSpacer);

    connect(cb_gamma, &QCheckBox::stateChanged, this, [this, cb_gamma](int state)
            { this->m_gamma = (state == Qt::Checked);
            m_sliders[0]->setEnabled(m_gamma);
            update(); });
    connect(cb_gamma_srgb, &QCheckBox::stateChanged, this, [this, cb_gamma_srgb](int state)
            { this->m_gamma_srgb = (state == Qt::Checked);
            update(); });
    connect(cb_gamma_srgb_fixed, &QCheckBox::stateChanged, this, [this, cb_gamma_srgb_fixed](int state)
            { this->m_gamma_srgb_fix = (state == Qt::Checked);
            update(); });
    return panel;
}
void Gamma_correction::onSliderValueChanged()
{
    gamma_value = m_sliders[0]->getValue();
    update();
}
// 伽马校正函数
QImage Gamma_correction::gammaCorrection(const QImage &image, float gamma)
{
    QImage result = image.convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < result.height(); ++y)
    {
        for (int x = 0; x < result.width(); ++x)
        {
            QRgb pixel = result.pixel(x, y);
            int r = qRed(pixel);
            int g = qGreen(pixel);
            int b = qBlue(pixel);
            int a = qAlpha(pixel);
            r = qBound(0, int(pow(r / 255.0f, gamma) * 255.0f), 255);
            g = qBound(0, int(pow(g / 255.0f, gamma) * 255.0f), 255);
            b = qBound(0, int(pow(b / 255.0f, gamma) * 255.0f), 255);
            result.setPixel(x, y, qRgba(r, g, b, a));
        }
    }
    return result;
}

// 加载纹理并进行伽马校正
std::unique_ptr<QOpenGLTexture> Gamma_correction::loadTexture(const QImage &_image, float gammaValue)
{
    QImage image = _image;
    image = this->gammaCorrection(image, gammaValue);
    std::unique_ptr<QOpenGLTexture> texture = std::make_unique<QOpenGLTexture>(image);
    return texture;
}

std::unique_ptr<QOpenGLTexture> Gamma_correction::loadTexture_SRB(const QImage &_image)
{
    QImage image = _image;
    QImage result = image.convertToFormat(QImage::Format_ARGB32);
    std::unique_ptr<QOpenGLTexture> texture = std::make_unique<QOpenGLTexture>(image);
    if (!texture->create())
    {
        qDebug() << "Failed to create texture";
        return nullptr;
    }
    texture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
    texture->setMagnificationFilter(QOpenGLTexture::Linear);
    texture->setWrapMode(QOpenGLTexture::Repeat);

    QOpenGLTexture::PixelFormat dataFormat;
    QOpenGLTexture::PixelType pixelType;
    QOpenGLTexture::TextureFormat internalFormat;
    dataFormat = QOpenGLTexture::BGRA;
    pixelType = QOpenGLTexture::UInt8;
    internalFormat = QOpenGLTexture::SRGB8_Alpha8;
    // 检查纹理的大小和数据指针是否有效
    if (image.width() > 0 && image.height() > 0 && image.constBits())
    {
        texture->setData(image.width(), image.height(), dataFormat, pixelType, image.constBits());
    }
    else
    {
        qDebug() << "Invalid image data for texture";
        return nullptr;
    }
    return texture;
}
