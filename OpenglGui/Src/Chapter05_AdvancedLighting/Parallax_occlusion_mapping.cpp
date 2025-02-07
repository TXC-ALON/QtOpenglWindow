
#include "Parallax_occlusion_mapping.h"

Parallax_occlusion_mapping::Parallax_occlusion_mapping(QWidget *parent)
    : GLWidget(parent),
      m_camera(this)
{
}

Parallax_occlusion_mapping::~Parallax_occlusion_mapping()
{
    makeCurrent();
    delete diffuseMap;
    delete normalMap;
    doneCurrent();
}

void Parallax_occlusion_mapping::initializeGL()
{
    initializeOpenGLFunctions();

    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glEnable(GL_DEPTH_TEST);

    m_shader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/05_parallax_mapping/parallax_occlusion_mapping.vs",
                                            ":/Resources/shaders/05_Advanced_Lighting/05_parallax_mapping/parallax_occlusion_mapping.fs");
    light_cube_shader = std::make_unique<ShaderUtil>(":/Resources/shaders/02_Lighting/01_Basic_Lighting/light_cube.vert",
                                                     ":/Resources/shaders/02_Lighting/01_Basic_Lighting/light_cube.frag");

    diffuseMap = new QOpenGLTexture(QImage(":/Resources/textures/bricks2.jpg").mirrored());
    normalMap = new QOpenGLTexture(QImage(":/Resources/textures/bricks2_normal.jpg").mirrored());
    heightMap = new QOpenGLTexture(QImage(":/Resources/textures/bricks2_disp.jpg").mirrored());

    m_shader->bind();
    m_shader->setUniformValue("diffuseMap", 0);
    m_shader->setUniformValue("normalMap", 1);
    m_shader->setUniformValue("depthMap", 2);
}

void Parallax_occlusion_mapping::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}

void Parallax_occlusion_mapping::paintGL()
{
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    m_shader->bind();

    QMatrix4x4 projection;
    projection.perspective(m_camera.getFov(), width() * 1.0 / height(), 0.1f, 100.0f);
    QMatrix4x4 view = m_camera.getViewMatrix();
    QMatrix4x4 model;

    m_shader->setUniformValue("projection", projection);
    m_shader->setUniformValue("view", view);
    m_shader->setUniformValue("model", model);
    m_shader->setUniformValue("viewPos", m_camera.getCameraPos());
    m_shader->setUniformValue("lightPos", lightPos);
    // m_shader->setUniformValue("use_parallax_mapping", use_parallax_mapping);
    m_shader->setUniformValue("heightScale", heightScale);

    diffuseMap->bind(0);
    normalMap->bind(1);
    heightMap->bind(2);

    renderQuad();
    renderLightCube();
}

bool Parallax_occlusion_mapping::event(QEvent *e)
{
    m_camera.handle(e);
    return QWidget::event(e);
}

QWidget *Parallax_occlusion_mapping::createControlPanel()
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
        connect(light_position_spinbox, &PositionSpinbox::spinbox_valueChanged, this, &Parallax_occlusion_mapping::onPositionChanged);
    }
    // QCheckBox *cb_use_parallax_mapping = new QCheckBox("使用视差贴图", this);
    // cb_use_parallax_mapping->setChecked(use_parallax_mapping);
    // layout->addWidget(cb_use_parallax_mapping);

    QStringList text;
    text << "视差偏移值:";
    std::vector<float> default_value = {heightScale};
    std::vector<std::vector<double>> range = {{0, 1}};
    // 可以尝试一下别的范围值 std::vector<std::vector<double>> range = {{-10, 10}};
    std::vector<double> steps = {0.001};
    for (int i = 0; i < text.size(); ++i)
    {
        m_sliders.push_back(new SliderWithLabel(text[i], range[i][0], range[i][1], steps[i], default_value[i], this, -1, 3));
        layout->addWidget(m_sliders[i]);
        connect(m_sliders[i], SIGNAL(slider_valueChanged()), this, SLOT(onSliderValueChanged()));
    }

    // connect(cb_use_parallax_mapping, &QCheckBox::stateChanged, this, [this, cb_use_parallax_mapping](int state)
    //         { this->use_parallax_mapping = (state == Qt::Checked);
    //         update(); });

    QSpacerItem *verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
    layout->addItem(verticalSpacer);
    return panel;
}

void Parallax_occlusion_mapping::onSliderValueChanged()
{
    heightScale = m_sliders[0]->getValue();
    update();
}

void Parallax_occlusion_mapping::onPositionChanged()
{
    double pos_x = light_position_spinbox->getValueX();
    double pos_y = light_position_spinbox->getValueY();
    double pos_z = light_position_spinbox->getValueZ();
    lightPos = QVector3D(pos_x, pos_y, pos_z);
    update();
}
void Parallax_occlusion_mapping::renderQuad()
{

    if (!quadVAO.isCreated())
    {
        // positions
        QVector3D pos1(-1.0f, 1.0f, 0.0f);
        QVector3D pos2(-1.0f, -1.0f, 0.0f);
        QVector3D pos3(1.0f, -1.0f, 0.0f);
        QVector3D pos4(1.0f, 1.0f, 0.0f);
        // texture coordinates
        QVector2D uv1(0.0f, 1.0f);
        QVector2D uv2(0.0f, 0.0f);
        QVector2D uv3(1.0f, 0.0f);
        QVector2D uv4(1.0f, 1.0f);
        // normal vector
        QVector3D nm(0.0f, 0.0f, 1.0f);

        // calculate tangent/bitangent vectors of both triangles
        QVector3D tangent1, bitangent1;
        QVector3D tangent2, bitangent2;
        // triangle 1
        QVector3D edge1 = pos2 - pos1;
        QVector3D edge2 = pos3 - pos1;
        QVector2D deltaUV1 = uv2 - uv1;
        QVector2D deltaUV2 = uv3 - uv1;

        float f = 1.0f / (deltaUV1.x() * deltaUV2.y() - deltaUV2.x() * deltaUV1.y());

        tangent1.setX(f * (deltaUV2.y() * edge1.x() - deltaUV1.y() * edge2.x()));
        tangent1.setY(f * (deltaUV2.y() * edge1.y() - deltaUV1.y() * edge2.y()));
        tangent1.setZ(f * (deltaUV2.y() * edge1.z() - deltaUV1.y() * edge2.z()));

        bitangent1.setX(f * (-deltaUV2.x() * edge1.x() + deltaUV1.x() * edge2.x()));
        bitangent1.setY(f * (-deltaUV2.x() * edge1.y() + deltaUV1.x() * edge2.y()));
        bitangent1.setZ(f * (-deltaUV2.x() * edge1.z() + deltaUV1.x() * edge2.z()));

        // triangle 2
        edge1 = pos3 - pos1;
        edge2 = pos4 - pos1;
        deltaUV1 = uv3 - uv1;
        deltaUV2 = uv4 - uv1;

        f = 1.0f / (deltaUV1.x() * deltaUV2.y() - deltaUV2.x() * deltaUV1.y());

        tangent2.setX(f * (deltaUV2.y() * edge1.x() - deltaUV1.y() * edge2.x()));
        tangent2.setY(f * (deltaUV2.y() * edge1.y() - deltaUV1.y() * edge2.y()));
        tangent2.setZ(f * (deltaUV2.y() * edge1.z() - deltaUV1.y() * edge2.z()));

        bitangent2.setX(f * (-deltaUV2.x() * edge1.x() + deltaUV1.x() * edge2.x()));
        bitangent2.setY(f * (-deltaUV2.x() * edge1.y() + deltaUV1.x() * edge2.y()));
        bitangent2.setZ(f * (-deltaUV2.x() * edge1.z() + deltaUV1.x() * edge2.z()));

        float quadVertices[] = {
            // positions            // normal         // texcoords  // tangent                          // bitangent
            pos1.x(), pos1.y(), pos1.z(), nm.x(), nm.y(), nm.z(), uv1.x(), uv1.y(), tangent1.x(), tangent1.y(), tangent1.z(), bitangent1.x(), bitangent1.y(), bitangent1.z(),
            pos2.x(), pos2.y(), pos2.z(), nm.x(), nm.y(), nm.z(), uv2.x(), uv2.y(), tangent1.x(), tangent1.y(), tangent1.z(), bitangent1.x(), bitangent1.y(), bitangent1.z(),
            pos3.x(), pos3.y(), pos3.z(), nm.x(), nm.y(), nm.z(), uv3.x(), uv3.y(), tangent1.x(), tangent1.y(), tangent1.z(), bitangent1.x(), bitangent1.y(), bitangent1.z(),

            pos1.x(), pos1.y(), pos1.z(), nm.x(), nm.y(), nm.z(), uv1.x(), uv1.y(), tangent2.x(), tangent2.y(), tangent2.z(), bitangent2.x(), bitangent2.y(), bitangent2.z(),
            pos3.x(), pos3.y(), pos3.z(), nm.x(), nm.y(), nm.z(), uv3.x(), uv3.y(), tangent2.x(), tangent2.y(), tangent2.z(), bitangent2.x(), bitangent2.y(), bitangent2.z(),
            pos4.x(), pos4.y(), pos4.z(), nm.x(), nm.y(), nm.z(), uv4.x(), uv4.y(), tangent2.x(), tangent2.y(), tangent2.z(), bitangent2.x(), bitangent2.y(), bitangent2.z()};

        quadVAO.create();
        quadVAO.bind();
        quadVBO.create();
        quadVBO.bind();
        quadVBO.allocate(quadVertices, sizeof(quadVertices));

        m_shader->enableAttributeArray(0);
        m_shader->setAttributeBuffer(0, GL_FLOAT, 0, 3, 14 * sizeof(float));

        m_shader->enableAttributeArray(1);
        m_shader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 3, 14 * sizeof(float));

        m_shader->enableAttributeArray(2);
        m_shader->setAttributeBuffer(2, GL_FLOAT, 6 * sizeof(float), 2, 14 * sizeof(float));

        m_shader->enableAttributeArray(3);
        m_shader->setAttributeBuffer(3, GL_FLOAT, 8 * sizeof(float), 3, 14 * sizeof(float));

        m_shader->enableAttributeArray(4);
        m_shader->setAttributeBuffer(4, GL_FLOAT, 11 * sizeof(float), 3, 14 * sizeof(float));

        quadVAO.release();
    }

    quadVAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, 6);
    quadVAO.release();
}

void Parallax_occlusion_mapping::renderLightCube()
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
