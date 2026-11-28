#include "PBR_IBL_Specular.h"
#include "GeometryUtil.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QImage>
#include <algorithm>

PBR_IBL_Specular::PBR_IBL_Specular(QWidget *parent)
    : GLWidget(parent),
      m_camera(this)
{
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

PBR_IBL_Specular::~PBR_IBL_Specular()
{
    makeCurrent();

    unsigned int textures[4] = {m_prefilterMap, m_brdfLUT, m_irradianceMap, m_envCubemap};
    for (int i = 0; i < 4; ++i)
    {
        if (textures[i] != 0)
        {
            glDeleteTextures(1, &textures[i]);
        }
    }
    m_prefilterMap = 0;
    m_brdfLUT = 0;
    m_irradianceMap = 0;
    m_envCubemap = 0;

    m_ibl.reset();
    m_albedoMap.reset();
    m_shader.reset();

    m_sphereVBO.destroy();
    m_sphereVAO.destroy();

    doneCurrent();
}

void PBR_IBL_Specular::initializeGL()
{
    initializeOpenGLFunctions();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    m_shader = std::make_unique<ShaderUtil>(":/Resources/shaders/06_PBR/03_IBL_Specular/pbr_ibl_spec.vs",
                                            ":/Resources/shaders/06_PBR/03_IBL_Specular/pbr_ibl_spec.fs");

    m_albedoMap = std::make_unique<QOpenGLTexture>(QImage(":/Resources/textures/marble.jpg").mirrored());
    m_albedoMap->setWrapMode(QOpenGLTexture::Repeat);
    m_albedoMap->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
    m_albedoMap->setMagnificationFilter(QOpenGLTexture::Linear);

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

    // ---- 预计算 ----
    m_ibl = std::make_unique<IBLUtil>(static_cast<QOpenGLFunctions_3_3_Core *>(this),
                                      ":/Resources/shaders/06_PBR/02_IBL/skybox.vs",
                                      ":/Resources/shaders/06_PBR/02_IBL/skybox.fs");

    m_envCubemap = m_ibl->createEnvironmentCubemap(IBLUtil::skyboxFaces(), &m_envSize);
    m_irradianceMap = m_ibl->createIrradianceMap(m_envCubemap,
                                                 ":/Resources/shaders/06_PBR/02_IBL/irradiance_conversion.vs",
                                                 ":/Resources/shaders/06_PBR/02_IBL/irradiance_conversion.fs",
                                                 32);
    m_prefilterMap = m_ibl->createPrefilterMap(m_envCubemap,
                                               ":/Resources/shaders/06_PBR/03_IBL_Specular/prefilter.vs",
                                               ":/Resources/shaders/06_PBR/03_IBL_Specular/prefilter.fs",
                                               128, m_prefilterMipLevels, 256, m_envSize);
    m_brdfLUT = m_ibl->createBRDFLUT(":/Resources/shaders/06_PBR/03_IBL_Specular/brdf.vs",
                                     ":/Resources/shaders/06_PBR/03_IBL_Specular/brdf.fs",
                                     512);

    m_shader->bind();
    m_shader->setUniformValue("albedoMap", 0);
    m_shader->setUniformValue("irradianceMap", 1);
    m_shader->setUniformValue("prefilterMap", 2);
    m_shader->setUniformValue("brdfLUT", 3);
    m_shader->release();
}

void PBR_IBL_Specular::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}

void PBR_IBL_Specular::paintGL()
{
    // 预计算过程会改动视口，这里每次绘制都恢复成设备像素尺寸
    glViewport(0, 0, static_cast<int>(width() * devicePixelRatioF()), static_cast<int>(height() * devicePixelRatioF()));
    glClearColor(0.02f, 0.02f, 0.02f, 1.0f);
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
    m_shader->setUniformValue("maxReflectionLod", m_maxReflectionLod);
    m_shader->setUniformValue("albedoTint", QVector3D(1.0f, 1.0f, 1.0f));

    m_albedoMap->bind(0);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_irradianceMap);
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_prefilterMap);
    glActiveTexture(GL_TEXTURE3);
    glBindTexture(GL_TEXTURE_2D, m_brdfLUT);
    glActiveTexture(GL_TEXTURE0);

    renderSpheres();

    m_shader->release();
    m_albedoMap->release(0);

    if (m_show_skybox)
    {
        m_ibl->renderSkybox(m_envCubemap, projection, view);
    }
}

void PBR_IBL_Specular::renderSpheres()
{
    const float offsetX = (m_nbCols - 1) * m_spacing * 0.5f;
    const float offsetY = (m_nbRows - 1) * m_spacing * 0.5f;

    m_sphereVAO.bind();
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
            m_shader->setUniformValue("roughness", std::max(0.05f, roughness));

            glDrawArrays(GL_TRIANGLES, 0, m_sphereVertexCount);
        }
    }
    m_sphereVAO.release();
}

bool PBR_IBL_Specular::event(QEvent *e)
{
    m_camera.handle(e);
    return QWidget::event(e);
}

QWidget *PBR_IBL_Specular::createControlPanel()
{
    QWidget *panel = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(panel);

    QLabel *hint = new QLabel("镜面反射 = 预过滤环境贴图 × BRDF 查找表\n(分裂求和近似)", panel);
    layout->addWidget(hint);

    QStringList text;
    text << "环境光强度:" << "曝光:" << "最大反射 LOD:";
    std::vector<float> default_value = {m_ambientStrength, m_exposure, m_maxReflectionLod};
    std::vector<std::vector<double>> range = {{0.0, 3.0}, {0.1, 5.0}, {0.0, 5.0}};
    std::vector<double> steps = {0.01, 0.01, 0.01};
    std::vector<int> postfix = {2, 2, 2};

    for (int i = 0; i < text.size(); ++i)
    {
        m_sliders.push_back(new SliderWithLabel(text[i], range[i][0], range[i][1], steps[i], default_value[i], panel, i, postfix[i]));
        layout->addWidget(m_sliders[i]);
        connect(m_sliders[i], SIGNAL(slider_valueChanged(int)), this, SLOT(onSliderValueChanged()));
    }

    m_cb_show_skybox = new QCheckBox("显示天空盒", panel);
    m_cb_show_skybox->setChecked(m_show_skybox);
    layout->addWidget(m_cb_show_skybox);
    connect(m_cb_show_skybox, &QCheckBox::stateChanged, this, &PBR_IBL_Specular::onShowSkyboxChanged);

    QSpacerItem *verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
    layout->addItem(verticalSpacer);

    return panel;
}

void PBR_IBL_Specular::onSliderValueChanged()
{
    if (m_sliders.size() < 3)
    {
        return;
    }
    m_ambientStrength = static_cast<float>(m_sliders[0]->getValue());
    m_exposure = static_cast<float>(m_sliders[1]->getValue());
    m_maxReflectionLod = static_cast<float>(m_sliders[2]->getValue());
    update();
}

void PBR_IBL_Specular::onShowSkyboxChanged(int state)
{
    m_show_skybox = (state == Qt::Checked);
    update();
}
