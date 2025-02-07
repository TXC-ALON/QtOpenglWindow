#pragma once
#include "glWidget.h"
#include "CameraUtil.h"
#include "ModelUtil.h"
#include "Light.h"
#include "ShaderUtil.h"
#include "SliderWithLabel.h"
class Parallax_occlusion_mapping : public GLWidget
{
    Q_OBJECT
public:
    Q_INVOKABLE Parallax_occlusion_mapping(QWidget *parent = nullptr);
    ~Parallax_occlusion_mapping();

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
    CameraUtil m_camera;

    QOpenGLVertexArrayObject quadVAO;
    QOpenGLBuffer quadVBO;

    void renderQuad();
    void renderLightCube();

    std::unique_ptr<ShaderUtil> m_shader;
    std::unique_ptr<ShaderUtil> light_cube_shader;
    QOpenGLTexture *diffuseMap;
    QOpenGLTexture *normalMap;
    QOpenGLTexture *heightMap;

    QOpenGLVertexArrayObject lightcubeVAO;
    QOpenGLBuffer lightcubeVBO;

    QVector3D lightPos = QVector3D(0.5f, 1.0f, 0.3f);

    float heightScale = 0.1;
    // control
    PositionSpinbox *light_position_spinbox = nullptr;
    bool use_parallax_mapping = true;
    void onPositionChanged();
    std::vector<SliderWithLabel *> m_sliders;
private slots:
    void onSliderValueChanged();
};
