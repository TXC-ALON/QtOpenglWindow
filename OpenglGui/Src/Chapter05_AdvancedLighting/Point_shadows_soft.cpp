#include "Point_shadows_soft.h"
#include <QDebug>
#include <QFile>
#include <QImage>

Point_shadows_soft::Point_shadows_soft(QWidget *parent)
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
}

Point_shadows_soft::~Point_shadows_soft()
{
    makeCurrent();
    woodTexture->destroy();
    doneCurrent();
}

void Point_shadows_soft::initializeGL()
{
    initializeOpenGLFunctions();

    // Enable depth testing
    glEnable(GL_DEPTH_TEST);

    // shader初始化
    {
        m_shader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/03_shadow_mapping/3_2_point_shadows/point_shadows.vs",
                                                ":/Resources/shaders/05_Advanced_Lighting/03_shadow_mapping/3_2_point_shadows/point_shadows_soft.fs");

        m_shader_depth_shadow = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/03_shadow_mapping/3_2_point_shadows/point_shadows.vs",
                                                             ":/Resources/shaders/05_Advanced_Lighting/03_shadow_mapping/3_2_point_shadows/point_shadows_show_depth_soft.fs");

        simpleDepthShader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/03_shadow_mapping/3_2_point_shadows/point_shadows_depth.vs",
                                                         ":/Resources/shaders/05_Advanced_Lighting/03_shadow_mapping/3_2_point_shadows/point_shadows_depth.fs",
                                                         ":/Resources/shaders/05_Advanced_Lighting/03_shadow_mapping/3_2_point_shadows/point_shadows_depth.gs");
        light_cube_shader = std::make_unique<ShaderUtil>(":/Resources/shaders/02_Lighting/01_Basic_Lighting/light_cube.vert",
                                                         ":/Resources/shaders/02_Lighting/01_Basic_Lighting/light_cube.frag");
    }
    // Load textures
    woodTexture = std::make_unique<QOpenGLTexture>(QImage(":/Resources/textures/wood.png").mirrored());

    // init framebuffer
    initframebuffer();

    // Shader configuration
    m_shader->bind();
    m_shader->setUniformValue("diffuseTexture", 0);
    m_shader->setUniformValue("depthMap", 1);
    m_shader->release();

    lightPos = QVector3D(0.0f, 0.0f, 0.0f);
}

void Point_shadows_soft::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}

void Point_shadows_soft::paintGL()
{
    // Clear the screen
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // 0. create depth cubemap transformation matrices
    // -----------------------------------------------
    float near_plane = 1.0f;
    float far_plane = 25.0f;
    QMatrix4x4 shadowProj;
    QMatrix4x4 shadowView;
    shadowProj.perspective(90.0f, (float)SHADOW_WIDTH / (float)SHADOW_HEIGHT, near_plane, far_plane);
    std::vector<QMatrix4x4> shadowTransforms;
    shadowView.lookAt(lightPos, lightPos + QVector3D(1.0, 0.0, 0.0), QVector3D(0.0, -1.0, 0.0));
    shadowTransforms.push_back(shadowProj * shadowView);
    shadowView.setToIdentity();
    shadowView.lookAt(lightPos, lightPos + QVector3D(-1.0, 0.0, 0.0), QVector3D(0.0, -1.0, 0.0));
    shadowTransforms.push_back(shadowProj * shadowView);
    shadowView.setToIdentity();
    shadowView.lookAt(lightPos, lightPos + QVector3D(0.0, 1.0, 0.0), QVector3D(0.0, 0.0, 1.0));
    shadowTransforms.push_back(shadowProj * shadowView);
    shadowView.setToIdentity();
    shadowView.lookAt(lightPos, lightPos + QVector3D(0.0, -1.0, 0.0), QVector3D(0.0, 0.0, -1.0));
    shadowTransforms.push_back(shadowProj * shadowView);
    shadowView.setToIdentity();
    shadowView.lookAt(lightPos, lightPos + QVector3D(0.0, 0.0, 1.0), QVector3D(0.0, -1.0, 0.0));
    shadowTransforms.push_back(shadowProj * shadowView);
    shadowView.setToIdentity();
    shadowView.lookAt(lightPos, lightPos + QVector3D(0.0, 0.0, -1.0), QVector3D(0.0, -1.0, 0.0));
    shadowTransforms.push_back(shadowProj * shadowView);
    // 1. render scene to depth cubemap
    // --------------------------------
    glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    glClear(GL_DEPTH_BUFFER_BIT);
    simpleDepthShader->bind();
    for (unsigned int i = 0; i < 6; ++i)
    {
        std::string str = "shadowMatrices[" + std::to_string(i) + "]";
        simpleDepthShader->setUniformValue(str.c_str(), shadowTransforms[i]);
    }
    simpleDepthShader->setUniformValue("far_plane", GLfloat(25.0));
    simpleDepthShader->setUniformValue("lightPos", lightPos);
    // renderplane(simpleDepthShader);
    renderScene(simpleDepthShader);
    glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());
    // 2. render scene as normal
    glViewport(0, 0, width() * ratio, height() * ratio);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    QMatrix4x4 projection;
    projection.perspective(m_camera.getFov(), width() * 1.0 / height(), 0.1f, 100.0f);
    QMatrix4x4 view = m_camera.getViewMatrix();
    if (!show_depth_map)
    {
        m_shader->bind();
        m_shader->setUniformValue("projection", projection);
        m_shader->setUniformValue("view", view);
        m_shader->setUniformValue("lightPos", lightPos);
        m_shader->setUniformValue("viewPos", m_camera.getCameraPos());
        m_shader->setUniformValue("shadows", true);
        m_shader->setUniformValue("far_plane", GLfloat(25.0));
        woodTexture->bind(0);
        m_shader->setUniformValue("depthMap", 1);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_CUBE_MAP, depthCubeMap);
        renderScene(m_shader);
    }
    else
    {
        m_shader_depth_shadow->bind();
        m_shader_depth_shadow->setUniformValue("projection", projection);
        m_shader_depth_shadow->setUniformValue("view", view);
        m_shader_depth_shadow->setUniformValue("lightPos", lightPos);
        m_shader_depth_shadow->setUniformValue("viewPos", m_camera.getCameraPos());
        m_shader_depth_shadow->setUniformValue("shadows", true);
        m_shader_depth_shadow->setUniformValue("far_plane", GLfloat(25.0));
        m_shader_depth_shadow->setUniformValue("depthMap", 1);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_CUBE_MAP, depthCubeMap);
        renderScene(m_shader_depth_shadow);
    }

    // m_shader->bind();
    // QMatrix4x4 projection;
    // projection.perspective(m_camera.getFov(), width() * 1.0 / height(), 0.1f, 100.0f);
    // QMatrix4x4 view = m_camera.getViewMatrix();
    // m_shader->setUniformValue("projection", projection);
    // m_shader->setUniformValue("view", view);

    // m_shader->setUniformValue("lightPos", lightPos);
    // m_shader->setUniformValue("viewPos", m_camera.getCameraPos());
    // m_shader->setUniformValue("shadows", true);
    // m_shader->setUniformValue("far_plane", GLfloat(25.0));
    // woodTexture->bind(0);
    // m_shader->setUniformValue("depthMap", 1);
    // glActiveTexture(GL_TEXTURE1);
    // glBindTexture(GL_TEXTURE_CUBE_MAP, depthCubeMap);

    // if (!show_depth_map)
    // {
    //     renderScene(m_shader);
    // }
    // else
    // {
    //     renderScene(m_shader_depth_shadow);
    // }

    glDisable(GL_CULL_FACE);
    renderLightCube();
    glEnable(GL_CULL_FACE);
}

bool Point_shadows_soft::event(QEvent *e)
{
    m_camera.handle(e);
    return QWidget::event(e);
}

void Point_shadows_soft::initframebuffer()
{
    // configure depth map FBO // -----------------------
    glGenFramebuffers(1, &depthMapFBO);
    // create depth cubemap texture

    glGenTextures(1, &depthCubeMap);
    glBindTexture(GL_TEXTURE_CUBE_MAP, depthCubeMap);
    for (unsigned int i = 0; i < 6; ++i)
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);

    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    // attach depth texture as FBO's depth buffer
    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, depthCubeMap, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        qDebug() << "ERROR::FRAMEBUFFER:: Framebuffer is not complete!";

    glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());
}

QWidget *Point_shadows_soft::createControlPanel()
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
        connect(light_position_spinbox, &PositionSpinbox::spinbox_valueChanged, this, &Point_shadows_soft::onPositionChanged);
    }
    QCheckBox *cb_show_depth_map = new QCheckBox("显示深度贴图", this);
    cb_show_depth_map->setChecked(show_depth_map);
    layout->addWidget(cb_show_depth_map);
    connect(cb_show_depth_map, &QCheckBox::stateChanged, this, [this, cb_show_depth_map](int state)
            { this->show_depth_map = (state == Qt::Checked);
            update(); });

    QSpacerItem *verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
    layout->addItem(verticalSpacer);
    return panel;
}

void Point_shadows_soft::onPositionChanged()
{
    double pos_x = light_position_spinbox->getValueX();
    double pos_y = light_position_spinbox->getValueY();
    double pos_z = light_position_spinbox->getValueZ();
    lightPos = QVector3D(pos_x, pos_y, pos_z);
    update();
}
void Point_shadows_soft::renderScene(std::unique_ptr<ShaderUtil> &shader)
{
    // renderplane(shader);
    QMatrix4x4 model;
    float box_scale = 5.0;
    model.scale(box_scale);
    shader->setUniformValue("model", model);
    float boxRadius = box_scale;
    QVector3D viewPos = m_camera.getCameraPos();
    if (viewPos.x() > boxRadius || viewPos.x() < -boxRadius || viewPos.y() > boxRadius || viewPos.y() < -boxRadius || viewPos.z() > boxRadius || viewPos.z() < -boxRadius)
        shader->setUniformValue("reverse_normals", 0);
    else
        shader->setUniformValue("reverse_normals", 1); // A small little hack to invert normals when drawing cube from the inside so lighting still works.

    glDisable(GL_CULL_FACE); // note that we disable culling here since we render 'inside' the cube instead of the usual 'outside' which throws off the normal culling methods.
    shader->setUniformValue("reverse_normals", 1);
    renderCube();
    shader->setUniformValue("reverse_normals", 0); // and of course disable it
    glEnable(GL_CULL_FACE);

    // Render cubes
    model.setToIdentity();
    model.translate(QVector3D(4.0f, -3.5f, 0.0));
    model.scale(0.5f);
    shader->setUniformValue("model", model);
    renderCube();

    model.setToIdentity();
    model.translate(QVector3D(2.0f, 3.0f, 1.0));
    model.scale(0.75f);
    shader->setUniformValue("model", model);
    renderCube();

    model.setToIdentity();
    model.translate(QVector3D(-3.0f, -1.0f, 0.0));

    model.scale(0.5f);
    shader->setUniformValue("model", model);
    renderCube();

    model.setToIdentity();
    model.translate(QVector3D(-1.5f, 1.0f, 1.5));
    model.scale(0.5f);
    shader->setUniformValue("model", model);
    renderCube();

    model.setToIdentity();
    model.translate(QVector3D(-1.5f, 2.0f, -3.0));
    model.rotate(60.0f, QVector3D(1.0f, 0.0f, 1.0f));
    model.scale(0.75f);
    shader->setUniformValue("model", model);
    renderCube();
}

void Point_shadows_soft::renderCube()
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

void Point_shadows_soft::renderLightCube()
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

unsigned int Point_shadows_soft::loadTexture(const QString &path)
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
