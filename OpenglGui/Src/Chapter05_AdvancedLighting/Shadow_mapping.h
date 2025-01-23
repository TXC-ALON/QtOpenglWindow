#pragma once
#include "glWidget.h"
#include "CameraUtil.h"
#include "ModelUtil.h"
#include "Light.h"
#include "ShaderUtil.h"
#include <QOpenGLFramebufferObjectFormat>
#include "PositionSpinbox.h"
#include "SliderWithLabel.h"
class Shadow_mapping : public GLWidget
{
    Q_OBJECT
public:
    Q_INVOKABLE Shadow_mapping(QWidget *parent = nullptr);
    ~Shadow_mapping();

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
    void renderScene(std::unique_ptr<ShaderUtil> &shader);
    void renderplane(std::unique_ptr<ShaderUtil> &shader);
    void renderCube();
    void renderLightCube();

    void renderQuad();
    unsigned int loadTexture(const QString &path);
    CameraUtil m_camera;

    // Shaders
    std::unique_ptr<ShaderUtil> m_shader;
    std::unique_ptr<ShaderUtil> simpleDepthShader;
    std::unique_ptr<ShaderUtil> debugDepthQuad;
    std::unique_ptr<ShaderUtil> light_cube_shader;

    // VAOs and VBOs
    QOpenGLVertexArrayObject planeVAO;
    QOpenGLBuffer planeVBO;
    QOpenGLVertexArrayObject cubeVAO;
    QOpenGLBuffer cubeVBO;
    QOpenGLVertexArrayObject lightcubeVAO;
    QOpenGLBuffer lightcubeVBO;
    QOpenGLVertexArrayObject quadVAO;
    QOpenGLBuffer quadVBO;

    // Textures
    std::unique_ptr<QOpenGLTexture> woodTexture;
    QOpenGLTexture *depthMap;

    // FBO
    std::unique_ptr<QOpenGLFramebufferObject> depthMapFBO;
    // Camera and light
    QMatrix4x4 lightSpaceMatrix;
    QVector3D lightPos;

    // Constants
    const unsigned int SHADOW_WIDTH = 1024;
    const unsigned int SHADOW_HEIGHT = 1024;
    qreal ratio;

    // control
    PositionSpinbox *light_position_spinbox = nullptr;
    QLabel *texture_wrap;
    std::vector<SliderWithLabel *> m_sliders;
    bool use_bias = true;
    bool use_pcf = true;
    bool reset_sample = true;
    float bias_value = 0.005;

    void onPositionChanged();
    void onToggleWrapModeButtonClicked();
    void updateDepthMapWrapMode(QOpenGLTexture::WrapMode wrapMode);
private slots:
    void onSliderValueChanged();
};
