#ifndef PBR_IBL_SPECULAR_H
#define PBR_IBL_SPECULAR_H

#include "glWidget.h"
#include "CameraUtil.h"
#include "ShaderUtil.h"
#include "SliderWithLabel.h"
#include "IBLUtil.h"

#include <QCheckBox>
#include <QVector3D>
#include <vector>

// 6.3.2 IBL：镜面反射
// 用预过滤环境贴图 + BRDF 积分查找表实现分裂求和近似
class PBR_IBL_Specular : public GLWidget
{
    Q_OBJECT
public:
    Q_INVOKABLE PBR_IBL_Specular(QWidget *parent = nullptr);
    ~PBR_IBL_Specular();

protected:
    virtual void initializeGL() override;
    virtual void resizeGL(int w, int h) override;
    virtual void paintGL() override;
    virtual bool event(QEvent *e) override;

public:
    QWidget *createControlPanel() override;

signals:
    void initialized();

private:
    void renderSpheres();

private:
    CameraUtil m_camera;

    QOpenGLVertexArrayObject m_sphereVAO;
    QOpenGLBuffer m_sphereVBO;
    int m_sphereVertexCount = 0;

    std::unique_ptr<ShaderUtil> m_shader;
    std::unique_ptr<QOpenGLTexture> m_albedoMap;
    std::unique_ptr<IBLUtil> m_ibl;

    unsigned int m_envCubemap = 0;
    unsigned int m_irradianceMap = 0;
    unsigned int m_prefilterMap = 0;
    unsigned int m_brdfLUT = 0;
    int m_envSize = 512;
    int m_prefilterMipLevels = 5;

    QVector3D m_lightPositions[4];
    QVector3D m_lightColors[4];

    int m_nbRows = 7;
    int m_nbCols = 7;
    float m_spacing = 1.3f;
    float m_radius = 0.5f;

    float m_ambientStrength = 1.0f;
    float m_lightIntensity = 300.0f;
    float m_exposure = 1.0f;
    float m_ao = 1.0f;
    float m_maxReflectionLod = 4.0f;
    bool m_show_skybox = true;

    std::vector<SliderWithLabel *> m_sliders;
    QCheckBox *m_cb_show_skybox = nullptr;

private slots:
    void onSliderValueChanged();
    void onShowSkyboxChanged(int state);
};

#endif // PBR_IBL_SPECULAR_H
