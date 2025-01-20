#include "Advanced_lighting.h"

Advanced_lighting::Advanced_lighting(QWidget *parent)
    : GLWidget(parent),
      m_camera(this)
{
}

Advanced_lighting::~Advanced_lighting()
{
    makeCurrent();

    m_texture->destroy();

    doneCurrent();
}

void Advanced_lighting::initializeGL()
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
        m_shader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/01_advanced_lighting/advanced_lighting.vert",
                                                ":/Resources/shaders/05_Advanced_Lighting/01_advanced_lighting/advanced_lighting.frag");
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
        m_texture = std::make_unique<QOpenGLTexture>(QImage(":/Resources/textures/wood.png").mirrored());
        m_shader->bind();
        m_shader->setUniformValue("texture1", 0);
    }
    // 相机类初始化
    m_camera.init();
}

void Advanced_lighting::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}

void Advanced_lighting::paintGL()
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
    m_shader->setUniformValue("lightPos", QVector3D(0.0, 0.0, 0.0));
    m_shader->setUniformValue("blinn", m_Blinn);
    m_shader->setUniformValue("ambientStrength", m_AmbientStrength);
    m_shader->setUniformValue("specularStrength", m_SpecularStrength);
    m_shader->setUniformValue("specularShininess", m_SpecularShininess);
    // floor
    m_planeVAO.bind();
    m_texture->bind();
    glDrawArrays(GL_TRIANGLES, 0, 6);

    m_texture->release();
    m_planeVAO.release();
    m_shader->release();
}

bool Advanced_lighting::event(QEvent *e)
{
    m_camera.handle(e);
    return QWidget::event(e);
}

QWidget *Advanced_lighting::createControlPanel()
{
    QWidget *panel = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(panel);
    QCheckBox *cb_Blinn = new QCheckBox("Blinn", this);
    cb_Blinn->setChecked(false); // 设置为选中状态
    layout->addWidget(cb_Blinn);

    QStringList text;
    text << "m_AmbientStrength"
         << "m_SpecularStrength"
         << "m_SpecularShininess";
    std::vector<float> default_value = {m_AmbientStrength, m_SpecularStrength, m_SpecularShininess};
    std::vector<std::vector<int>> range = {{0, 1}, {0, 10}, {1, 1024}};
    std::vector<double> steps = {0.01, 0.01, 1};
    for (int i = 0; i < text.size(); ++i)
    {
        m_sliders.push_back(new SliderWithLabel(text[i], range[i][0], range[i][1], steps[i], default_value[i], this));
        layout->addWidget(m_sliders[i]);
        connect(m_sliders[i], SIGNAL(slider_valueChanged()), this, SLOT(onSliderValueChanged()));
    }
    QSpacerItem *verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
    layout->addItem(verticalSpacer);

    connect(cb_Blinn, &QCheckBox::stateChanged, this, [this, cb_Blinn](int state)
            { this->m_Blinn = (state == Qt::Checked);
            update(); });

    return panel;
}
void Advanced_lighting::onSliderValueChanged()
{
    m_AmbientStrength = m_sliders[0]->getValue();
    m_SpecularStrength = m_sliders[1]->getValue();
    m_SpecularShininess = m_sliders[2]->getValue();
    update();
}
