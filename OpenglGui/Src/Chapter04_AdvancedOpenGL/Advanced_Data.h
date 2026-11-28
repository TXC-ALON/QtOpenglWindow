
#pragma once
#include "glWidget.h"
#include "CameraUtil.h"
#include "ShaderUtil.h"
#include "SliderWithLabel.h"

#include <QElapsedTimer>
#include <QMatrix4x4>
#include <QVector3D>
#include <memory>
#include <vector>

class QCheckBox;
class QComboBox;
class QLabel;

// 4.7 高级数据
// 把一个 N×N 立方体阵列的所有模型矩阵塞进同一块大缓冲里，对比两种提交方式：
//   逐物体：每个立方体单独 glBufferSubData + 单独 drawcall
//   批处理：一次 glBufferSubData 写完整块 + 实例化数组，一次 drawArraysInstanced
class Advanced_Data : public GLWidget
{
    Q_OBJECT
public:
    Q_INVOKABLE Advanced_Data(QWidget *parent = nullptr);
    ~Advanced_Data();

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
    enum DrawStrategy
    {
        BatchInstanced = 0, // 实例化：1 次上传 + 1 次 drawcall
        PerObject = 1       // 逐物体：N 次上传 + N 次 drawcall
    };

    void buildCubeMesh();
    void rebuildModels();   // 按当前网格规模重算本地矩阵数组与配色
    void uploadBatch();     // 一次 glBufferSubData 上传全部矩阵
    void uploadPerObject(); // 每个矩阵各来一次 glBufferSubData
    void uploadColors();
    void drawBatch(const QMatrix4x4 &projection, const QMatrix4x4 &view);
    void drawPerObject(const QMatrix4x4 &projection, const QMatrix4x4 &view);
    void refreshStatsLabel();
    int instanceCount() const { return m_gridSize * m_gridSize; }

private:
    CameraUtil m_camera;

    QOpenGLVertexArrayObject m_cubeVAO;
    QOpenGLBuffer m_cubeVBO;

    // 大缓冲：所有实例的 model 矩阵紧凑排列，用 glBufferSubData 分块更新
    QOpenGLBuffer m_instanceVBO;
    QOpenGLBuffer m_colorVBO;
    QOpenGLVertexArrayObject m_instancedVAO;

    std::unique_ptr<ShaderUtil> m_shaderBatch;
    std::unique_ptr<ShaderUtil> m_shaderPerObject;

    // 缓存 uniform location，避免逐物体路径把字符串查找的开销算进对比结果
    int m_locModel = -1;
    int m_locColor = -1;

    // 注意：QMatrix4x4 对象里除了 16 个 float 还有 flag 字段，sizeof 不等于 64，
    // 直接把 std::vector<QMatrix4x4> 当连续 mat4 数组上传会错位。
    // 所以这里额外维护一份紧凑的 float 数组（每个矩阵 16 个 float）作为上传源。
    std::vector<float> m_matrixBuffer;
    std::vector<QMatrix4x4> m_models; // CPU 侧的矩阵数组，直接对应缓冲里的布局
    std::vector<QVector3D> m_colors;

    int m_gridSize = 10;    // N×N 个立方体
    float m_spacing = 1.6f; // 立方体间距
    float m_cubeSize = 0.9f;
    bool m_animate = true;  // 每帧重算并重新提交矩阵
    bool m_needRebuild = true;
    DrawStrategy m_strategy = BatchInstanced;
    float m_time = 0.0f;

    // 每帧统计
    int m_drawCalls = 0;
    int m_uploadCalls = 0;
    int m_uploadedBytes = 0;
    double m_submitMs = 0.0; // CPU 侧提交（上传 + 绘制）耗时，做了一点平滑
    double m_fps = 0.0;
    QElapsedTimer m_frameTimer;
    QElapsedTimer m_submitTimer;
    QElapsedTimer m_animTimer;
    qint64 m_lastStatUpdate = 0;
    int m_frameCounter = 0;

    SliderWithLabel *m_slider_grid = nullptr;
    QComboBox *m_combo_strategy = nullptr;
    QCheckBox *m_cb_animate = nullptr;
    QLabel *m_label_stats = nullptr;

private slots:
    void onSliderValueChanged();
    void onStrategyChanged(int index);
    void onAnimateChanged(int state);
};
