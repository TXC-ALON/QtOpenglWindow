#ifndef SSAO_H
#define SSAO_H

#include "glWidget.h"
#include "CameraUtil.h"
#include "ShaderUtil.h"
#include "SliderWithLabel.h"

#include <QCheckBox>
#include <QLabel>
#include <QVector2D>
#include <QVector3D>
#include <vector>

// 5.10 SSAO：屏幕空间环境光遮蔽
// 在像素法线的半球里撒采样点，统计被邻近几何遮挡的比例，压暗环境光
class SSAO : public GLWidget
{
    Q_OBJECT
public:
    Q_INVOKABLE SSAO(QWidget *parent = nullptr);
    ~SSAO();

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
    void createKernel();
    void createNoiseTexture();

    void geometryPass(const QMatrix4x4 &projection, const QMatrix4x4 &view);
    void ssaoPass(const QMatrix4x4 &projection, const QMatrix4x4 &view);
    void blurPass();
    void lightingPass();
    void drawLightBoxes(const QMatrix4x4 &projection, const QMatrix4x4 &view);

private:
    CameraUtil m_camera;

    std::unique_ptr<ShaderUtil> m_gBufferShader;
    std::unique_ptr<ShaderUtil> m_ssaoShader;
    std::unique_ptr<ShaderUtil> m_blurShader;
    std::unique_ptr<ShaderUtil> m_lightingShader;
    std::unique_ptr<ShaderUtil> m_lightBoxShader;
    std::unique_ptr<QOpenGLTexture> m_diffuseMap;
    unsigned int m_noiseTextureId = 0;

    QOpenGLVertexArrayObject m_cubeVAO;
    QOpenGLBuffer m_cubeVBO;
    int m_cubeVertexCount = 0;

    QOpenGLVertexArrayObject m_quadVAO;
    QOpenGLBuffer m_quadVBO;

    QOpenGLVertexArrayObject m_lightVAO;
    QOpenGLBuffer m_lightVBO;

    // G-Buffer
    unsigned int m_gBufferFBO = 0;
    unsigned int m_gPosition = 0;
    unsigned int m_gNormal = 0;
    unsigned int m_gAlbedo = 0;
    unsigned int m_rboDepth = 0;

    // SSAO 与模糊
    unsigned int m_ssaoFBO = 0;
    unsigned int m_ssaoColorBuffer = 0;
    unsigned int m_ssaoBlurFBO = 0;
    unsigned int m_ssaoBlurColorBuffer = 0;

    int m_bufferWidth = 0;
    int m_bufferHeight = 0;

    std::vector<QVector3D> m_kernel;
    std::vector<QVector3D> m_lightPositions;
    std::vector<QVector3D> m_lightColors;
    std::vector<SceneObject> m_objects;

    // 可调参数
    int m_kernelSize = 64;
    float m_radius = 0.8f;
    float m_bias = 0.025f;
    float m_ambientStrength = 0.45f;
    float m_lightIntensity = 1.0f;
    float m_aoStrength = 1.0f;
    bool m_showAO = false;
    bool m_showLights = true;
    bool m_gammaCorrect = true;

    std::vector<SliderWithLabel *> m_sliders;
    QCheckBox *m_cb_show_ao = nullptr;
    QCheckBox *m_cb_show_lights = nullptr;
    QCheckBox *m_cb_gamma = nullptr;
    QLabel *m_infoLabel = nullptr;

private slots:
    void onSliderValueChanged();
    void onShowAOChanged(int state);
    void onShowLightsChanged(int state);
    void onGammaChanged(int state);
};

#endif // SSAO_H
