
#pragma once
#include "glWidget.h"
#include "CameraUtil.h"
#include "ModelUtil.h"
#include "Light.h"
#include "ShaderUtil.h"
#include "OpenGLUniformbufferObject.h"
#include "SliderWithLabel.h"
class Advanced_lighting : public GLWidget
{
    Q_OBJECT
public:
    Q_INVOKABLE Advanced_lighting(QWidget *parent = nullptr);
    ~Advanced_lighting();

protected:
    virtual void initializeGL() override;
    virtual void resizeGL(int w, int h) override;
    virtual void paintGL() override;
    virtual bool event(QEvent *e) override;

public:
    QWidget *createControlPanel() override;
private slots:
    void onSliderValueChanged();
signals:
    void initialized();

private:
    QOpenGLVertexArrayObject m_planeVAO;
    QOpenGLBuffer m_planeVBO;

    std::unique_ptr<ShaderUtil> m_shader;

    std::unique_ptr<QOpenGLTexture> m_texture;

    CameraUtil m_camera;

    std::vector<SliderWithLabel *> m_sliders;
    bool m_Blinn = false;
    float m_AmbientStrength = 0.1;
    float m_SpecularStrength = 0.5;
    float m_SpecularShininess = 100;
};
