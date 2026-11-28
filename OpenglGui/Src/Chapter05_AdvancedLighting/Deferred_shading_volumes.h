#ifndef DEFERRED_SHADING_VOLUMES_H
#define DEFERRED_SHADING_VOLUMES_H

#include "glWidget.h"
#include "CameraUtil.h"
#include "ShaderUtil.h"
#include "SliderWithLabel.h"

#include <QCheckBox>
#include <QLabel>
#include <QVector3D>
#include <vector>

// 5.9 延迟着色（光源体积）：光照 pass 只画光源影响范围的球，
// 用模板测试保证每个像素对每个光源只计算一次
class Deferred_shading_volumes : public GLWidget
{
    Q_OBJECT
public:
    Q_INVOKABLE Deferred_shading_volumes(QWidget *parent = nullptr);
    ~Deferred_shading_volumes();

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
    struct SceneObject
    {
        QVector3D position;
        QVector3D scale;
        float rotateY = 0.0f;
    };

    void createGBuffer();
    void destroyGBuffer();
    void createMeshes();
    void createLights();

    void geometryPass(const QMatrix4x4 &projection, const QMatrix4x4 &view);
    void lightVolumePass(const QMatrix4x4 &projection, const QMatrix4x4 &view);
    void compositePass();
    void drawLightBoxes(const QMatrix4x4 &projection, const QMatrix4x4 &view);
    void drawQuad();
    void drawSphere();

private:
    CameraUtil m_camera;

    std::unique_ptr<ShaderUtil> m_gBufferShader;
    std::unique_ptr<ShaderUtil> m_volumeShader;
    std::unique_ptr<ShaderUtil> m_finalShader;
    std::unique_ptr<ShaderUtil> m_lightBoxShader;
    std::unique_ptr<QOpenGLTexture> m_diffuseMap;

    QOpenGLVertexArrayObject m_cubeVAO;
    QOpenGLBuffer m_cubeVBO;
    int m_cubeVertexCount = 0;

    QOpenGLVertexArrayObject m_quadVAO;
    QOpenGLBuffer m_quadVBO;

    QOpenGLVertexArrayObject m_sphereVAO;
    QOpenGLBuffer m_sphereVBO;
    int m_sphereVertexCount = 0;

    QOpenGLVertexArrayObject m_lightVAO;
    QOpenGLBuffer m_lightVBO;

    // G-Buffer（深度用 depth-stencil，光源体积的模板测试要用）
    unsigned int m_gBufferFBO = 0;
    unsigned int m_gPosition = 0;
    unsigned int m_gNormal = 0;
    unsigned int m_gAlbedoSpec = 0;
    unsigned int m_rboDepthStencil = 0;

    // 光照累加缓冲（带 depth-stencil，模板 pass 和光照 pass 都在它上面做）
    unsigned int m_lightingFBO = 0;
    unsigned int m_lightingTexture = 0;
    unsigned int m_rboLightingDepthStencil = 0;

    int m_bufferWidth = 0;
    int m_bufferHeight = 0;

    std::vector<QVector3D> m_lightPositions;
    std::vector<QVector3D> m_lightColors;
    std::vector<SceneObject> m_objects;

    // 可调参数
    int m_lightCount = 32;
    float m_lightIntensity = 1.0f;
    float m_ambientStrength = 0.05f;
    float m_specularStrength = 0.6f;
    float m_lightRadius = 4.0f;
    bool m_showLights = true;
    bool m_gammaCorrect = true;

    std::vector<SliderWithLabel *> m_sliders;
    QCheckBox *m_cb_show_lights = nullptr;
    QCheckBox *m_cb_gamma = nullptr;
    QLabel *m_infoLabel = nullptr;

private slots:
    void onSliderValueChanged();
    void onShowLightsChanged(int state);
    void onGammaChanged(int state);
};

#endif // DEFERRED_SHADING_VOLUMES_H
