#include "PBR_Lighting.h"
#include "GeometryUtil.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QImage>
#include <algorithm>

PBR_Lighting::PBR_Lighting(QWidget *parent)
    : GLWidget(parent),
      m_camera(this)
{
    // 四个不同色温的点光源，围绕球阵分布
    m_lightPositions[0] = QVector3D(5.0f, 4.0f, 6.0f);
    m_lightPositions[1] = QVector3D(-6.0f, 3.0f, 5.0f);
    m_lightPositions[2] = QVector3D(4.0f, -4.0f, 5.0f);
    m_lightPositions[3] = QVector3D(-5.0f, -4.0f, 4.0f);

    m_lightColors[0] = QVector3D(1.0f, 1.0f, 1.0f);
    m_lightColors[1] = QVector3D(1.0f, 0.55f, 0.25f);
    m_lightColors[2] = QVector3D(0.25f, 0.55f, 1.0f);
    m_lightColors[3] = QVector3D(1.0f, 0.35f, 0.6f);

    m_camera.setCameraPos(QVector3D(0.0f, 0.0f, 13.0f));
}

PBR_Lighting::~PBR_Lighting()
{
    makeCurrent();

    m_sphereVBO.destroy();
    m_sphereVAO.destroy();
    m_lightVBO.destroy();
    m_lightVAO.destroy();

    m_albedoMap.reset();
    m_shader.reset();
    m_lightShader.reset();

    doneCurrent();
}

void PBR_Lighting::initializeGL()
{
    initializeOpenGLFunctions();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    m_shader = std::make_unique<ShaderUtil>(":/Resources/shaders/06_PBR/01_Lighting/pbr.vs",
                                            ":/Resources/shaders/06_PBR/01_Lighting/pbr.fs");
    m_lightShader = std::make_unique<ShaderUtil>(":/Resources/shaders/06_PBR/01_Lighting/light_cube.vs",
                                                 ":/Resources/shaders/06_PBR/01_Lighting/light_cube.fs");

    m_albedoMap = std::make_unique<QOpenGLTexture>(QImage(":/Resources/textures/marble.jpg").mirrored());
    m_albedoMap->setWrapMode(QOpenGLTexture::Repeat);
    m_albedoMap->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
    m_albedoMap->setMagnificationFilter(QOpenGLTexture::Linear);

    // 球体网格
    {
        std::vector<float> vertices = GeometryUtil::createSphere(m_radius, 64, 32);
        m_sphereVertexCount = static_cast<int>(vertices.size() / 8);

        m_sphereVAO.create();
        m_sphereVAO.bind();

        m_sphereVBO.create();
        m_sphereVBO.bind();
        m_sphereVBO.allocate(vertices.data(), static_cast<int>(vertices.size() * sizeof(float)));

        m_shader->bind();
        m_shader->enableAttributeArray(0);
        m_shader->setAttributeBuffer(0, GL_FLOAT, 0, 3, 8 * sizeof(float));
        m_shader->enableAttributeArray(1);
        m_shader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 3, 8 * sizeof(float));
        m_shader->enableAttributeArray(2);
        m_shader->setAttributeBuffer(2, GL_FLOAT, 6 * sizeof(float), 2, 8 * sizeof(float));

        m_sphereVAO.release();
    }

    // 光源立方体
    {
        std::vector<float> vertices = GeometryUtil::createSkyboxCube();

        m_lightVAO.create();
        m_lightVAO.bind();

        m_lightVBO.create();
        m_lightVBO.bind();
        m_lightVBO.allocate(vertices.data(), static_cast<int>(vertices.size() * sizeof(float)));

        m_lightShader->bind();
        m_lightShader->enableAttributeArray(0);
        m_lightShader->setAttributeBuffer(0, GL_FLOAT, 0, 3, 3 * sizeof(float));

        m_lightVAO.release();
    }

    m_shader->bind();
    m_shader->setUniformValue("albedoMap", 0);
    m_shader->release();
}

void PBR_Lighting::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}

void PBR_Lighting::paintGL()
{
    glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    QMatrix4x4 projection;
    projection.perspective(m_camera.getFov(), width() * 1.0f / height(), 0.1f, 100.0f);
    QMatrix4x4 view = m_camera.getViewMatrix();

    m_shader->bind();
    m_shader->setUniformValue("projection", projection);
    m_shader->setUniformValue("view", view);
    m_shader->setUniformValue("camPos", m_camera.getCameraPos());
    m_shader->setUniformValueArray("lightPositions", m_lightPositions, 4);
    m_shader->setUniformValueArray("lightColors", m_lightColors, 4);
    m_shader->setUniformValue("ambientStrength", m_ambientStrength);
    m_shader->setUniformValue("lightIntensity", m_lightIntensity);
    m_shader->setUniformValue("exposure", m_exposure);
    m_shader->setUniformValue("ao", m_ao);
    m_shader->setUniformValue("albedoTint", QVector3D(1.0f, 1.0f, 1.0f));

    m_albedoMap->bind(0);

    const float offsetX = (m_nbCols - 1) * m_spacing * 0.5f;
    const float offsetY = (m_nbRows - 1) * m_spacing * 0.5f;

    for (int row = 0; row < m_nbRows; ++row)
    {
        for (int col = 0; col < m_nbCols; ++col)
        {
            QMatrix4x4 model;
            model.translate(col * m_spacing - offsetX, row * m_spacing - offsetY, 0.0f);

            const float metallic = m_nbRows > 1 ? static_cast<float>(row) / (m_nbRows - 1) : 0.0f;
            const float roughness = m_nbCols > 1 ? static_cast<float>(col) / (m_nbCols - 1) : 0.0f;

            m_shader->setUniformValue("model", model);
            m_shader->setUniformValue("normalMatrix", model.normalMatrix());
            m_shader->setUniformValue("metallic", metallic);
            // 粗糙度太小会让 GGX 退化，这里和教程一样做下限约束
            m_shader->setUniformValue("roughness", std::max(0.05f, roughness));

            renderSphere();
        }
    }

    m_shader->release();
    m_albedoMap->release(0);

    if (m_show_lights)
    {
        renderLightCubes();
    }
}

void PBR_Lighting::renderSphere()
{
    m_sphereVAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, m_sphereVertexCount);
    m_sphereVAO.release();
}

void PBR_Lighting::renderLightCubes()
{
    QMatrix4x4 projection;
    projection.perspective(m_camera.getFov(), width() * 1.0f / height(), 0.1f, 100.0f);
    QMatrix4x4 view = m_camera.getViewMatrix();

    m_lightShader->bind();
    m_lightShader->setUniformValue("projection", projection);
    m_lightShader->setUniformValue("view", view);

    // 这里复用的是天空盒立方体（绕序是朝内的），画光源时先关掉面剔除
    glDisable(GL_CULL_FACE);

    m_lightVAO.bind();
    for (int i = 0; i < 4; ++i)
    {
        QMatrix4x4 model;
        model.translate(m_lightPositions[i]);
        model.scale(0.15f);

        m_lightShader->setUniformValue("model", model);
        m_lightShader->setUniformValue("lightColor", m_lightColors[i]);

        glDrawArrays(GL_TRIANGLES, 0, 36);
    }
    m_lightVAO.release();

    m_lightShader->release();

    glEnable(GL_CULL_FACE);
}

bool PBR_Lighting::event(QEvent *e)
{
    m_camera.handle(e);
    return QWidget::event(e);
}

QWidget *PBR_Lighting::createControlPanel()
{
    QWidget *panel = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(panel);

    QLabel *hint = new QLabel("行 = 金属度(下→上 0→1)\n列 = 粗糙度(左→右 0→1)", panel);
    layout->addWidget(hint);

    QStringList text;
    text << "环境光强度:" << "光源强度:" << "曝光:";
    std::vector<float> default_value = {m_ambientStrength, m_lightIntensity, m_exposure};
    std::vector<std::vector<double>> range = {{0.0, 1.0}, {0.0, 1000.0}, {0.1, 5.0}};
    std::vector<double> steps = {0.01, 1.0, 0.01};
    std::vector<int> postfix = {2, 0, 2};

    for (int i = 0; i < text.size(); ++i)
    {
        m_sliders.push_back(new SliderWithLabel(text[i], range[i][0], range[i][1], steps[i], default_value[i], panel, i, postfix[i]));
        layout->addWidget(m_sliders[i]);
        connect(m_sliders[i], SIGNAL(slider_valueChanged(int)), this, SLOT(onSliderValueChanged()));
    }

    m_cb_show_lights = new QCheckBox("显示光源", panel);
    m_cb_show_lights->setChecked(m_show_lights);
    layout->addWidget(m_cb_show_lights);
    connect(m_cb_show_lights, &QCheckBox::stateChanged, this, &PBR_Lighting::onShowLightsChanged);

    QSpacerItem *verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
    layout->addItem(verticalSpacer);

    return panel;
}

void PBR_Lighting::onSliderValueChanged()
{
    if (m_sliders.size() < 3)
    {
        return;
    }
    m_ambientStrength = static_cast<float>(m_sliders[0]->getValue());
    m_lightIntensity = static_cast<float>(m_sliders[1]->getValue());
    m_exposure = static_cast<float>(m_sliders[2]->getValue());
    update();
}

void PBR_Lighting::onShowLightsChanged(int state)
{
    m_show_lights = (state == Qt::Checked);
    update();
}
