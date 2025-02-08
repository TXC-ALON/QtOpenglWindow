
#pragma once
#include "glWidget.h"
#include "CameraUtil.h"
#include "ModelUtil.h"
#include "Light.h"
#include "ShaderUtil.h"
#include <QOpenGLFramebufferObjectFormat>
#include "PositionSpinbox.h"
#include "SliderWithLabel.h"
class Bloom : public GLWidget
{
    Q_OBJECT
public:
    Q_INVOKABLE Bloom(QWidget *parent = nullptr);
    ~Bloom();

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
    void renderCube(std::unique_ptr<ShaderUtil> &shader);
    void renderQuad(std::unique_ptr<ShaderUtil> &shader);

private:
    unsigned int loadTexture(const QString &path, bool gammaCorrection);

    CameraUtil m_camera;
    // Shaders
    std::unique_ptr<ShaderUtil> m_shader;
    std::unique_ptr<ShaderUtil> hdrShader;
    std::unique_ptr<ShaderUtil> shaderLight;

    // Textures
    unsigned int woodTexture;
    unsigned int containerTexture;

    // FBO
    unsigned int hdrFBO;
    unsigned int colorBuffer;
    unsigned int rboDepth;
    // VAO VBO
    QOpenGLVertexArrayObject cubeVAO;
    QOpenGLBuffer cubeVBO;
    QOpenGLVertexArrayObject quadVAO;
    QOpenGLBuffer quadVBO;
    // Light
    std::vector<QVector3D> lightPositions;
    std::vector<QVector3D> lightColors;
    // control
    bool hdr = true;
    float exposure = 1.0;
    qreal ratio;
    std::vector<SliderWithLabel *> m_sliders;
private slots:
    void onSliderValueChanged();
};
