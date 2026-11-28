#ifndef TEXT_RENDERING_H
#define TEXT_RENDERING_H

#include "glWidget.h"
#include "CameraUtil.h"
#include "ShaderUtil.h"
#include "SliderWithLabel.h"
#include "TextRenderer.h"

#include <QCheckBox>
#include <QComboBox>
#include <QElapsedTimer>
#include <QVector3D>
#include <memory>

class ColorButton;

// 7.2 文本渲染：QFont 烘焙字形图集 + 屏幕空间四边形，把 HUD 文字压在 3D 场景上
class TextRendering : public GLWidget
{
    Q_OBJECT
public:
    Q_INVOKABLE TextRendering(QWidget *parent = nullptr);
    ~TextRendering();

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
    void rebuildAtlas();
    void drawScene(int viewportWidth, int viewportHeight);
    void drawHud(int viewportWidth, int viewportHeight);
    void updateFps();

private slots:
    void onAtlasSizeChanged(int index);
    void onTextScaleChanged();
    void onTextColorChanged();
    void onShowSceneChanged(int state);

private:
    CameraUtil m_camera;

    std::unique_ptr<ShaderUtil> m_sceneShader;
    std::unique_ptr<ShaderUtil> m_textShader;
    std::unique_ptr<QOpenGLTexture> m_marble;
    std::unique_ptr<TextRenderer> m_text;

    QOpenGLVertexArrayObject m_sphereVAO;
    QOpenGLBuffer m_sphereVBO;
    int m_sphereVertexCount = 0;

    // 可调参数
    int m_atlasPixelSize = 48;
    float m_textScale = 1.0f;
    QVector3D m_textColor = QVector3D(1.0f, 1.0f, 1.0f);
    bool m_showScene = true;

    QComboBox *m_combo_size = nullptr;
    SliderWithLabel *m_slider_scale = nullptr;
    ColorButton *m_colorButton = nullptr;
    QCheckBox *m_cb_scene = nullptr;

    QElapsedTimer m_frameTimer;
    qint64 m_lastFpsTime = 0;
    int m_frameCount = 0;
    float m_fps = 0.0f;
};

#endif // TEXT_RENDERING_H
