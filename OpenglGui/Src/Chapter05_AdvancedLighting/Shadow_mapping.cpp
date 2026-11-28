#include "Shadow_mapping.h"
#include <QDebug>
#include <QFile>
#include <QImage>

Shadow_mapping::Shadow_mapping(QWidget *parent)
    : GLWidget(parent), lightPos(-2.0f, 4.0f, -1.0f), m_camera(this)
{
    // Enable depth testing
    QSurfaceFormat format;
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    setFormat(format);

    ratio = devicePixelRatioF();
}

Shadow_mapping::~Shadow_mapping()
{
    makeCurrent();
    woodTexture->destroy();
    delete depthMap;
    doneCurrent();
}

void Shadow_mapping::initializeGL()
{
    initializeOpenGLFunctions();

    // Enable depth testing
    glEnable(GL_DEPTH_TEST);

    // shader初始化
    {
        m_shader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/03_shadow_mapping/3_1_shadow_mapping/shadow_mapping.vs",
                                                ":/Resources/shaders/05_Advanced_Lighting/03_shadow_mapping/3_1_shadow_mapping/shadow_mapping.fs");
        simpleDepthShader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/03_shadow_mapping/3_1_shadow_mapping/shadow_mapping_depth.vs",
                                                         ":/Resources/shaders/05_Advanced_Lighting/03_shadow_mapping/3_1_shadow_mapping/shadow_mapping_depth.fs");
        debugDepthQuad = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/03_shadow_mapping/3_1_shadow_mapping/debug_quad.vs",
                                                      ":/Resources/shaders/05_Advanced_Lighting/03_shadow_mapping/3_1_shadow_mapping/debug_quad_depth.fs");
        light_cube_shader = std::make_unique<ShaderUtil>(":/Resources/shaders/02_Lighting/01_Basic_Lighting/light_cube.vert",
                                                         ":/Resources/shaders/02_Lighting/01_Basic_Lighting/light_cube.frag");
    }
    // Shader configuration
    m_shader->bind();
    m_shader->setUniformValue("diffuseTexture", 0);
    m_shader->setUniformValue("shadowMap", 1);
    m_shader->release();

    debugDepthQuad->bind();
    debugDepthQuad->setUniformValue("depthMap", 0);
    debugDepthQuad->release();

    // Load textures
    woodTexture = std::make_unique<QOpenGLTexture>(QImage(":/Resources/textures/wood.png").mirrored());
    // Configure depth map FBO
    depthMap = new QOpenGLTexture(QOpenGLTexture::Target2D);
    depthMap->setSize(SHADOW_WIDTH, SHADOW_HEIGHT);
    depthMap->setFormat(QOpenGLTexture::DepthFormat);
    depthMap->allocateStorage();
    depthMap->setMinificationFilter(QOpenGLTexture::Nearest);
    depthMap->setMagnificationFilter(QOpenGLTexture::Nearest);
    // 设置纹理的环绕方式为 GL_CLAMP_TO_BORDER
    // depthMap->setWrapMode(QOpenGLTexture::DirectionS, QOpenGLTexture::Repeat);
    // depthMap->setWrapMode(QOpenGLTexture::DirectionT, QOpenGLTexture::Repeat);
    depthMap->setWrapMode(QOpenGLTexture::DirectionS, QOpenGLTexture::ClampToBorder);
    depthMap->setWrapMode(QOpenGLTexture::DirectionT, QOpenGLTexture::ClampToBorder);

    // 设置纹理的边界颜色
    float borderColor[] = {1.0f, 1.0f, 1.0f, 1.0f};
    depthMap->setBorderColor(borderColor[0], borderColor[1], borderColor[2], borderColor[3]);

    depthMapFBO = std::make_unique<QOpenGLFramebufferObject>(SHADOW_WIDTH, SHADOW_HEIGHT, QOpenGLFramebufferObject::Depth);
    depthMapFBO->addColorAttachment(SHADOW_WIDTH, SHADOW_HEIGHT);
    depthMapFBO->bind();
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMap->textureId(), 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    depthMapFBO->release();

    // Set up plane VAO and VBO
    float planeVertices[] = {
        // positions            // normals         // texcoords
        25.0f, -0.5f, 25.0f, 0.0f, 1.0f, 0.0f, 25.0f, 0.0f,
        -25.0f, -0.5f, 25.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
        -25.0f, -0.5f, -25.0f, 0.0f, 1.0f, 0.0f, 0.0f, 25.0f,

        25.0f, -0.5f, 25.0f, 0.0f, 1.0f, 0.0f, 25.0f, 0.0f,
        -25.0f, -0.5f, -25.0f, 0.0f, 1.0f, 0.0f, 0.0f, 25.0f,
        25.0f, -0.5f, -25.0f, 0.0f, 1.0f, 0.0f, 25.0f, 25.0f};

    planeVAO.create();
    planeVAO.bind();
    planeVBO.create();
    planeVBO.bind();
    planeVBO.allocate(planeVertices, sizeof(planeVertices));

    simpleDepthShader->enableAttributeArray(0);
    simpleDepthShader->setAttributeBuffer(0, GL_FLOAT, 0, 3, 8 * sizeof(float));
    simpleDepthShader->enableAttributeArray(1);
    simpleDepthShader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 3, 8 * sizeof(float));
    simpleDepthShader->enableAttributeArray(2);
    simpleDepthShader->setAttributeBuffer(2, GL_FLOAT, 6 * sizeof(float), 2, 8 * sizeof(float));

    planeVAO.release();
}

void Shadow_mapping::resizeGL(int w, int h)
{
    // glViewport(0, 0, w * ratio, h * ratio);
    // depthMapFBO.reset(new QOpenGLFramebufferObject(SHADOW_WIDTH, SHADOW_HEIGHT, QOpenGLFramebufferObject::Depth));
    // // 重新绑定深度纹理到 FBO
    // depthMapFBO->bind();
    // glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMap->textureId(), 0);
    // glDrawBuffer(GL_NONE);
    // glReadBuffer(GL_NONE);
    // depthMapFBO->release();
    glViewport(0, 0, w, h);
}

void Shadow_mapping::paintGL()
{
    // Clear the screen
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Render depth map
    QMatrix4x4 lightProjection;
    lightProjection.ortho(-10.0f, 10.0f, -10.0f, 10.0f, 1.0f, 75.0f);
    QMatrix4x4 lightView;
    lightView.lookAt(lightPos, QVector3D(0.0f, 0.0f, 0.0f), QVector3D(0.0f, 1.0f, 0.0f));
    lightSpaceMatrix = lightProjection * lightView;

    depthMapFBO->bind();
    glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
    glClear(GL_DEPTH_BUFFER_BIT);
    simpleDepthShader->bind();
    simpleDepthShader->setUniformValue("lightSpaceMatrix", lightSpaceMatrix);

    // 尝试使用面剔除来优化阴影,效果不佳
    //  renderplane(simpleDepthShader);
    //  glEnable(GL_CULL_FACE);
    //  glCullFace(GL_FRONT);
    //  renderScene(simpleDepthShader);
    //  glCullFace(GL_BACK);
    //  glDisable(GL_CULL_FACE);

    renderplane(simpleDepthShader);
    renderScene(simpleDepthShader);
    depthMapFBO->release();

    // Render debug quad
    glViewport(0, 0, width() * ratio, height() * ratio);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // render scene as normal using the generated depth/shadow map
    m_shader->bind();
    QMatrix4x4 projection;
    projection.perspective(m_camera.getFov(), width() * 1.0 / height(), 0.1f, 100.0f);
    m_shader->setUniformValue("projection", projection);
    QMatrix4x4 view = m_camera.getViewMatrix();
    m_shader->setUniformValue("view", view);
    m_shader->setUniformValue("viewPos", m_camera.getCameraPos());
    m_shader->setUniformValue("lightPos", lightPos);
    m_shader->setUniformValue("lightSpaceMatrix", lightSpaceMatrix);
    m_shader->setUniformValue("use_bias", use_bias);
    m_shader->setUniformValue("bias_value", bias_value);
    m_shader->setUniformValue("use_pcf", use_pcf);
    m_shader->setUniformValue("reset_sample", reset_sample);

    woodTexture->bind(0);

    {
        // 和下面的等同
        //  glActiveTexture(GL_TEXTURE1);
        //  glBindTexture(GL_TEXTURE_2D, depthMap->textureId());
        //  m_shader->setUniformValue("diffuseTexture", 0);
        //  m_shader->setUniformValue("shadowMap", 1);

        // renderScene(m_shader);
        // m_shader->release();
        // // 3. Render Depth map to quad for visual debugging
        // debugDepthQuad->bind();
        // debugDepthQuad->setUniformValue("depthMap", 0);
        // debugDepthQuad->setUniformValue("near_plane", 1.0f);
        // debugDepthQuad->setUniformValue("far_plane", 7.5f);
        // glActiveTexture(GL_TEXTURE0);
        // glBindTexture(GL_TEXTURE_2D, depthMap->textureId());
    }
    depthMap->bind(1);
    renderplane(m_shader);
    renderScene(m_shader);
    m_shader->release();

    debugDepthQuad->bind();
    debugDepthQuad->setUniformValue("near_plane", 1.0f);
    debugDepthQuad->setUniformValue("far_plane", 7.5f);
    depthMap->bind(0);
    // renderQuad();

    renderLightCube();
}

bool Shadow_mapping::event(QEvent *e)
{
    m_camera.handle(e);
    return QWidget::event(e);
}

QWidget *Shadow_mapping::createControlPanel()
{
    QWidget *panel = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(panel);
    {
        QLabel *light_postion_Label = new QLabel("\n光源位置控制:", this);
        layout->addWidget(light_postion_Label);
        light_position_spinbox = new PositionSpinbox(-100, 100, 0.1, 0.0);
        layout->addWidget(light_position_spinbox);
        light_position_spinbox->setValueX(lightPos.x());
        light_position_spinbox->setValueY(lightPos.y());
        light_position_spinbox->setValueZ(lightPos.z());
        connect(light_position_spinbox, &PositionSpinbox::spinbox_valueChanged, this, &Shadow_mapping::onPositionChanged);
    }
    // 添加切换环绕方式的按钮

    texture_wrap = new QLabel("\n当前深度贴图环绕模式为: ClampToBorder", this);
    layout->addWidget(texture_wrap);
    QPushButton *toggleWrapModeButton = new QPushButton("切换深度贴图环绕方式", this);
    layout->addWidget(toggleWrapModeButton);

    QCheckBox *cb_set_shadow_fix = new QCheckBox("设置阴影偏移", this);
    cb_set_shadow_fix->setChecked(use_bias);
    layout->addWidget(cb_set_shadow_fix);

    QStringList text;
    text << "偏移值:";
    std::vector<float> default_value = {bias_value};
    std::vector<std::vector<double>> range = {{0, 0.05}};
    std::vector<double> steps = {0.001};
    for (int i = 0; i < text.size(); ++i)
    {
        m_sliders.push_back(new SliderWithLabel(text[i], range[i][0], range[i][1], steps[i], default_value[i], this, -1, -1));
        layout->addWidget(m_sliders[i]);
        connect(m_sliders[i], SIGNAL(slider_valueChanged()), this, SLOT(onSliderValueChanged()));
    }

    QCheckBox *cb_use_pcf = new QCheckBox("设置PCF", this);
    cb_use_pcf->setChecked(use_pcf);
    layout->addWidget(cb_use_pcf);

    QCheckBox *cb_reset_sample = new QCheckBox("越界重采样", this);
    cb_reset_sample->setChecked(reset_sample);
    layout->addWidget(cb_reset_sample);

    connect(cb_set_shadow_fix, &QCheckBox::stateChanged, this, [this, cb_set_shadow_fix](int state)
            { this->use_bias = (state == Qt::Checked);
            m_sliders[0]->setEnabled(use_bias);
            update(); });

    connect(cb_use_pcf, &QCheckBox::stateChanged, this, [this, cb_use_pcf](int state)
            { this->use_pcf = (state == Qt::Checked);
            update(); });
    connect(cb_reset_sample, &QCheckBox::stateChanged, this, [this, cb_reset_sample](int state)
            { this->reset_sample = (state == Qt::Checked);
            update(); });

    connect(toggleWrapModeButton, &QPushButton::clicked, this, &Shadow_mapping::onToggleWrapModeButtonClicked);

    QSpacerItem *verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
    layout->addItem(verticalSpacer);
    return panel;
}
void Shadow_mapping::onSliderValueChanged()
{
    bias_value = m_sliders[0]->getValue();
    update();
}
void Shadow_mapping::onToggleWrapModeButtonClicked()
{
    static bool useClampToBorder = true;

    if (useClampToBorder)
    {
        updateDepthMapWrapMode(QOpenGLTexture::Repeat);
        texture_wrap->setText("\n当前深度贴图环绕模式为: Repeat");
    }
    else
    {
        updateDepthMapWrapMode(QOpenGLTexture::ClampToBorder);
        texture_wrap->setText("\n当前深度贴图环绕模式为: ClampToBorder");
    }

    useClampToBorder = !useClampToBorder; // 切换状态
    update();                             // 触发重绘
}
void Shadow_mapping::updateDepthMapWrapMode(QOpenGLTexture::WrapMode wrapMode)
{
    makeCurrent(); // 确保在正确的OpenGL上下文中操作

    // 重新绑定深度贴图并设置新的环绕方式
    depthMap->bind();
    depthMap->setWrapMode(QOpenGLTexture::DirectionS, wrapMode);
    depthMap->setWrapMode(QOpenGLTexture::DirectionT, wrapMode);
    if (wrapMode == QOpenGLTexture::ClampToBorder)
    {
        float borderColor[] = {1.0f, 1.0f, 1.0f, 1.0f};
        depthMap->setBorderColor(borderColor[0], borderColor[1], borderColor[2], borderColor[3]);
    }
    depthMap->release();

    doneCurrent(); // 释放OpenGL上下文
}
void Shadow_mapping::onPositionChanged()
{
    double pos_x = light_position_spinbox->getValueX();
    double pos_y = light_position_spinbox->getValueY();
    double pos_z = light_position_spinbox->getValueZ();
    lightPos = QVector3D(pos_x, pos_y, pos_z);
    update();
}
void Shadow_mapping::renderScene(std::unique_ptr<ShaderUtil> &shader)
{
    // renderplane(shader);
    QMatrix4x4 model;
    // Render cubes
    model.setToIdentity();
    model.translate(QVector3D(0.0f, 1.5f, 0.0f));
    model.scale(0.5f);
    shader->setUniformValue("model", model);
    renderCube();

    model.setToIdentity();
    model.translate(QVector3D(2.0f, 0.0f, 1.0f));
    model.scale(0.5f);
    shader->setUniformValue("model", model);
    renderCube();

    model.setToIdentity();
    model.translate(QVector3D(-1.0f, 0.0f, 2.0f));
    model.rotate(60.0f, QVector3D(1.0f, 0.0f, 1.0f));
    model.scale(0.25f);
    shader->setUniformValue("model", model);
    renderCube();
}

void Shadow_mapping::renderplane(std::unique_ptr<ShaderUtil> &shader)
{
    // Render floor
    QMatrix4x4 model;
    model.setToIdentity();
    shader->setUniformValue("model", model);
    planeVAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, 6);
    planeVAO.release();
}

void Shadow_mapping::renderCube()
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

        simpleDepthShader->enableAttributeArray(0);
        simpleDepthShader->setAttributeBuffer(0, GL_FLOAT, 0, 3, 8 * sizeof(float));
        simpleDepthShader->enableAttributeArray(1);
        simpleDepthShader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 3, 8 * sizeof(float));
        simpleDepthShader->enableAttributeArray(2);
        simpleDepthShader->setAttributeBuffer(2, GL_FLOAT, 6 * sizeof(float), 2, 8 * sizeof(float));

        cubeVAO.release();
    }

    cubeVAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, 36);
    cubeVAO.release();
}

void Shadow_mapping::renderLightCube()
{
    if (!lightcubeVAO.isCreated())
    {
        GLfloat vertices[] = {
            -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f,
            0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f,
            0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f,
            0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f,
            -0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f,
            -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f,

            -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
            0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
            0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
            0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
            -0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
            -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f,

            -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f,
            -0.5f, 0.5f, -0.5f, -1.0f, 0.0f, 0.0f,
            -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f,
            -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f,
            -0.5f, -0.5f, 0.5f, -1.0f, 0.0f, 0.0f,
            -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f,

            0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f,
            0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
            0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
            0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f,
            0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f,
            0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f,

            -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f,
            0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f,
            0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f,
            0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f,
            -0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f,
            -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f,

            -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
            0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
            0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f,
            0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f,
            -0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f,
            -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f};

        lightcubeVAO.create();
        lightcubeVAO.bind();
        lightcubeVBO.create();
        lightcubeVBO.bind();
        lightcubeVBO.allocate(vertices, sizeof(vertices));

        light_cube_shader->setAttributeBuffer(0, GL_FLOAT, 0, 3, sizeof(GLfloat) * 6);
        light_cube_shader->enableAttributeArray(0);

        lightcubeVAO.release();
    }
    QMatrix4x4 model;
    model.setToIdentity();
    model.translate(lightPos);
    model.scale(0.1);
    light_cube_shader->bind();
    QMatrix4x4 projection;
    projection.perspective(m_camera.getFov(), width() * 1.0 / height(), 0.1f, 100.0f);
    light_cube_shader->setUniformValue("projection", projection);
    QMatrix4x4 view = m_camera.getViewMatrix();
    light_cube_shader->setUniformValue("view", view);
    light_cube_shader->setUniformValue("model", model);

    lightcubeVAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, 36);
    lightcubeVAO.release();
    light_cube_shader->release();
}

void Shadow_mapping::renderQuad()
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

        debugDepthQuad->enableAttributeArray(0);
        debugDepthQuad->setAttributeBuffer(0, GL_FLOAT, 0, 3, 5 * sizeof(float));
        debugDepthQuad->enableAttributeArray(1);
        debugDepthQuad->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 2, 5 * sizeof(float));

        quadVAO.release();
    }

    quadVAO.bind();
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    quadVAO.release();
}

unsigned int Shadow_mapping::loadTexture(const QString &path)
{
    QImage image(path);
    if (image.isNull())
    {
        qWarning() << "Failed to load texture:" << path;
        return 0;
    }

    QOpenGLTexture *texture = new QOpenGLTexture(image.mirrored());
    texture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
    texture->setMagnificationFilter(QOpenGLTexture::Linear);
    texture->setWrapMode(QOpenGLTexture::Repeat);

    return texture->textureId();
}
