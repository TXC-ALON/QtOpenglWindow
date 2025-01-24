#pragma once
#include "glWidget.h"
#include "CameraUtil.h"
#include "ModelUtil.h"
#include "Light.h"
#include "ShaderUtil.h"
#include <QOpenGLFramebufferObjectFormat>
#include "PositionSpinbox.h"
#include "SliderWithLabel.h"
class Point_shadows_soft : public GLWidget
{
    Q_OBJECT
public:
    Q_INVOKABLE Point_shadows_soft(QWidget *parent = nullptr);
    ~Point_shadows_soft();

protected:
    virtual void initializeGL() override;
    virtual void resizeGL(int w, int h) override;
    virtual void paintGL() override;
    virtual bool event(QEvent *e) override;
    void initframebuffer();

public:
    QWidget *createControlPanel() override;
signals:
    void initialized();

private:
    void renderScene(std::unique_ptr<ShaderUtil> &shader);
    void renderCube();
    void renderLightCube();

    unsigned int loadTexture(const QString &path);
    CameraUtil m_camera;

    // Shaders
    std::unique_ptr<ShaderUtil> m_shader;
    std::unique_ptr<ShaderUtil> m_shader_depth_shadow;

    std::unique_ptr<ShaderUtil> simpleDepthShader;
    std::unique_ptr<ShaderUtil> light_cube_shader;

    // VAOs and VBOs
    QOpenGLVertexArrayObject cubeVAO;
    QOpenGLBuffer cubeVBO;
    QOpenGLVertexArrayObject lightcubeVAO;
    QOpenGLBuffer lightcubeVBO;

    // Textures
    std::unique_ptr<QOpenGLTexture> woodTexture;

    // FBO
    unsigned int depthCubeMap;
    unsigned int depthMapFBO;

    // Camera and light
    QMatrix4x4 lightSpaceMatrix;
    QVector3D lightPos;

    // Constants
    const unsigned int SHADOW_WIDTH = 1024;
    const unsigned int SHADOW_HEIGHT = 1024;
    qreal ratio;

    // control
    PositionSpinbox *light_position_spinbox = nullptr;
    bool show_depth_map = false;
    void onPositionChanged();
};
