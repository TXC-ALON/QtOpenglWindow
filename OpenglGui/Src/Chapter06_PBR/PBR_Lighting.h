#ifndef PBR_LIGHTING_H
#define PBR_LIGHTING_H

#include "glWidget.h"
#include "CameraUtil.h"
#include "ShaderUtil.h"
#include "SliderWithLabel.h"

#include <QCheckBox>
#include <QVector3D>
#include <vector>

// 6.2 PBR 光照：用金属度 / 粗糙度矩阵演示 Cook-Torrance 的直观表现
class PBR_Lighting : public GLWidget
{
    Q_OBJECT
public:
    Q_INVOKABLE PBR_Lighting(QWidget *parent = nullptr);
    ~PBR_Lighting();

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
    void renderSphere();
    void renderLightCubes();

private:
    CameraUtil m_camera;

    QOpenGLVertexArrayObject m_sphereVAO;
    QOpenGLBuffer m_sphereVBO;
    int m_sphereVertexCount = 0;

    QOpenGLVertexArrayObject m_lightVAO;
    QOpenGLBuffer m_lightVBO;

    std::unique_ptr<ShaderUtil> m_shader;
    std::unique_ptr<ShaderUtil> m_lightShader;
    std::unique_ptr<QOpenGLTexture> m_albedoMap;

    // 四个点光源
    QVector3D m_lightPositions[4];
    QVector3D m_lightColors[4];

    // 球阵规模：行对应金属度，列对应粗糙度
    int m_nbRows = 7;
    int m_nbCols = 7;
    float m_spacing = 1.3f;
    float m_radius = 0.5f;

    // 可调参数
    float m_ambientStrength = 0.15f;
    float m_lightIntensity = 300.0f;
    float m_exposure = 1.0f;
    float m_ao = 1.0f;
    bool m_show_lights = true;

    std::vector<SliderWithLabel *> m_sliders;
    QCheckBox *m_cb_show_lights = nullptr;

private slots:
    void onSliderValueChanged();
    void onShowLightsChanged(int state);
};

#endif // PBR_LIGHTING_H
