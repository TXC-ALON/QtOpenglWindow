
#pragma once
#include "glWidget.h"
#include "CameraUtil.h"
#include "ModelUtil.h"
#include "Light.h"
#include "ShaderUtil.h"
#include "SliderWithLabel.h"
class Gamma_correction : public GLWidget
{
    Q_OBJECT
public:
    Q_INVOKABLE Gamma_correction(QWidget *parent = nullptr);
    ~Gamma_correction();

protected:
    virtual void initializeGL() override;
    virtual void resizeGL(int w, int h) override;
    virtual void paintGL() override;
    virtual bool event(QEvent *e) override;

public:
    QWidget *createControlPanel() override;
signals:
    void initialized();
private slots:
    void onSliderValueChanged();

private:
    QOpenGLVertexArrayObject m_planeVAO;
    QOpenGLBuffer m_planeVBO;

    std::unique_ptr<ShaderUtil> m_shader;
    QImage m_originalImage;
    std::unique_ptr<QOpenGLTexture> m_texture;
    std::unique_ptr<QOpenGLTexture> m_texture_gamma_fixed;

    std::vector<QVector3D> m_pointLightColors;
    std::vector<QVector3D> m_pointLightPositions;

    CameraUtil m_camera;
    bool m_gamma = false;
    bool m_gamma_srgb = false;
    bool m_gamma_srgb_fix = false;

    std::vector<SliderWithLabel *> m_sliders;
    float gamma_value = 2.2;

    QImage gammaCorrection(const QImage &image, float gamma);
    std::unique_ptr<QOpenGLTexture> loadTexture(const QImage &image, float gammaValue = 2.2f);
    std::unique_ptr<QOpenGLTexture> loadTexture_SRB(const QImage &image);
};
