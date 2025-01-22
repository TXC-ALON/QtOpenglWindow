
#pragma once
#include "glWidget.h"
#include "CameraUtil.h"
#include "ModelUtil.h"
#include "Light.h"
#include "ShaderUtil.h"
#include <QOpenGLFramebufferObjectFormat>
class Shadow_mapping_depth : public GLWidget
{
    Q_OBJECT
public:
    Q_INVOKABLE Shadow_mapping_depth(QWidget *parent = nullptr);
    ~Shadow_mapping_depth();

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
    void renderCube();
    void renderQuad();
    void saveDepthTextureToImage(const QString &filePath);
    CameraUtil m_camera;

    std::unique_ptr<ShaderUtil> simpleDepthShader;
    std::unique_ptr<ShaderUtil> debugDepthQuad;

    QOpenGLVertexArrayObject m_planeVAO, m_cubeVAO, m_quadVAO;
    QOpenGLBuffer m_planeVBO, m_cubeVBO, m_quadVBO;

    std::unique_ptr<QOpenGLTexture> m_texture;
    const unsigned int SHADOW_WIDTH = 1024, SHADOW_HEIGHT = 1024;
    std::unique_ptr<QOpenGLFramebufferObject> depthMapFBO;
    GLuint depthMap;
    QMatrix4x4 lightProjection, lightView, lightSpaceMatrix;
    QVector3D lightPos;
    qreal ratio;
};
