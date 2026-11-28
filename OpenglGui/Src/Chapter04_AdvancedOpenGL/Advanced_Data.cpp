
#include "Advanced_Data.h"
#include "GeometryUtil.h"

#include <QCheckBox>
#include <QColor>
#include <QComboBox>
#include <QLabel>
#include <QVBoxLayout>
#include <algorithm>
#include <cmath>

Advanced_Data::Advanced_Data(QWidget *parent)
    : GLWidget(parent),
      m_camera(this)
{
    m_camera.setCameraPos(QVector3D(0.0f, 0.0f, 32.0f));
}

Advanced_Data::~Advanced_Data()
{
    makeCurrent();

    m_colorVBO.destroy();
    m_instanceVBO.destroy();
    m_cubeVBO.destroy();
    m_instancedVAO.destroy();
    m_cubeVAO.destroy();

    m_shaderBatch.reset();
    m_shaderPerObject.reset();

    doneCurrent();
}

void Advanced_Data::initializeGL()
{
    initializeOpenGLFunctions();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    m_shaderBatch = std::make_unique<ShaderUtil>(":/Resources/shaders/04_Advanced/10_Advanced_data/batch.vert",
                                                 ":/Resources/shaders/04_Advanced/10_Advanced_data/batch.frag");
    m_shaderPerObject = std::make_unique<ShaderUtil>(":/Resources/shaders/04_Advanced/10_Advanced_data/batch_model.vert",
                                                     ":/Resources/shaders/04_Advanced/10_Advanced_data/batch.frag");

    m_locModel = m_shaderPerObject->uniformLocation("model");
    m_locColor = m_shaderPerObject->uniformLocation("objectColor");

    buildCubeMesh();

    // 大缓冲按最大规模一次性申请，之后只用 glBufferSubData 填数据，绝不重新 allocate
    const int maxInstances = 16 * 16;

    m_instanceVBO.create();
    m_instanceVBO.bind();
    m_instanceVBO.setUsagePattern(QOpenGLBuffer::DynamicDraw);
    m_instanceVBO.allocate(maxInstances * 16 * sizeof(float));

    m_colorVBO.create();
    m_colorVBO.bind();
    m_colorVBO.setUsagePattern(QOpenGLBuffer::DynamicDraw);
    m_colorVBO.allocate(maxInstances * 3 * sizeof(float));

    // 实例化 VAO：顶点属性走 cubeVBO，矩阵和配色挂在实例缓冲上（divisor = 1）
    m_instancedVAO.create();
    m_instancedVAO.bind();

    m_cubeVBO.bind();
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(3 * sizeof(float)));

    m_instanceVBO.bind();
    for (int i = 0; i < 4; ++i)
    {
        const int loc = 2 + i;
        glEnableVertexAttribArray(loc);
        glVertexAttribPointer(loc, 4, GL_FLOAT, GL_FALSE, 16 * sizeof(float),
                              (void *)(4 * i * sizeof(float)));
        glVertexAttribDivisor(loc, 1); // 每个实例前进一格，而不是每个顶点
    }

    m_colorVBO.bind();
    glEnableVertexAttribArray(6);
    glVertexAttribPointer(6, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glVertexAttribDivisor(6, 1);

    m_instancedVAO.release();

    m_frameTimer.start();
    m_lastStatUpdate = 0;
    m_animTimer.start();

    rebuildModels();
}

void Advanced_Data::buildCubeMesh()
{
    std::vector<float> vertices = GeometryUtil::createCube(1.0f);

    m_cubeVAO.create();
    m_cubeVAO.bind();

    m_cubeVBO.create();
    m_cubeVBO.bind();
    m_cubeVBO.setUsagePattern(QOpenGLBuffer::StaticDraw);
    m_cubeVBO.allocate(vertices.data(), static_cast<int>(vertices.size() * sizeof(float)));

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(3 * sizeof(float)));

    m_cubeVAO.release();
}

void Advanced_Data::rebuildModels()
{
    const int n = instanceCount();
    m_models.resize(n);
    m_colors.resize(n);
    m_matrixBuffer.resize(static_cast<size_t>(n) * 16);

    const float offset = (m_gridSize - 1) * m_spacing * 0.5f;

    for (int y = 0; y < m_gridSize; ++y)
    {
        for (int x = 0; x < m_gridSize; ++x)
        {
            const int idx = y * m_gridSize + x;

            // 每个立方体自转，相位错开，保证每帧矩阵都不一样
            const float phase = m_time * 45.0f + (x + y) * 18.0f;

            QMatrix4x4 model;
            model.translate(x * m_spacing - offset, y * m_spacing - offset, 0.0f);
            model.rotate(phase, QVector3D(0.55f, 1.0f, 0.35f));
            model.scale(m_cubeSize);

            m_models[idx] = model;
            // 摊平成 16 个 float，贴着缓冲里的布局
            const float *raw = model.constData();
            for (int k = 0; k < 16; ++k)
            {
                m_matrixBuffer[static_cast<size_t>(idx) * 16 + k] = raw[k];
            }

            const float hue = (n > 1) ? static_cast<float>(idx) / (n - 1) : 0.0f;
            const QColor c = QColor::fromHsvF(0.62f * hue, 0.55f, 0.95f);
            m_colors[idx] = QVector3D(c.redF(), c.greenF(), c.blueF());
        }
    }

    m_uploadedBytes = n * static_cast<int>(16 * sizeof(float));
}

void Advanced_Data::uploadBatch()
{
    const int n = instanceCount();

    m_instanceVBO.bind();
    // 一次调用把整块矩阵写进去：数据在 CPU 侧本来就是连续排列的
    glBufferSubData(GL_ARRAY_BUFFER, 0, n * 16 * sizeof(float), m_matrixBuffer.data());
    m_instanceVBO.release();

    m_uploadCalls = 1;
}

void Advanced_Data::uploadPerObject()
{
    const int n = instanceCount();

    m_instanceVBO.bind();
    // 教程开头那种“每个物体各自提交”的做法：N 次小批量拷贝，每次只有 64 字节
    for (int i = 0; i < n; ++i)
    {
        glBufferSubData(GL_ARRAY_BUFFER, i * 16 * sizeof(float), 16 * sizeof(float),
                        m_matrixBuffer.data() + static_cast<size_t>(i) * 16);
    }
    m_instanceVBO.release();

    m_uploadCalls = n;
}

void Advanced_Data::uploadColors()
{
    const int n = instanceCount();
    if (n <= 0)
    {
        return;
    }

    m_colorVBO.bind();
    glBufferSubData(GL_ARRAY_BUFFER, 0, n * 3 * sizeof(float), m_colors.data());
    m_colorVBO.release();
}

void Advanced_Data::drawBatch(const QMatrix4x4 &projection, const QMatrix4x4 &view)
{
    m_shaderBatch->bind();
    m_shaderBatch->setUniformValue("projection", projection);
    m_shaderBatch->setUniformValue("view", view);
    m_shaderBatch->setUniformValue("lightDir", QVector3D(-0.45f, -0.8f, -0.6f));
    m_shaderBatch->setUniformValue("camPos", m_camera.getCameraPos());

    QOpenGLVertexArrayObject::Binder binder(&m_instancedVAO);
    glDrawArraysInstanced(GL_TRIANGLES, 0, 36, instanceCount());

    m_shaderBatch->release();
    m_drawCalls = 1;
}

void Advanced_Data::drawPerObject(const QMatrix4x4 &projection, const QMatrix4x4 &view)
{
    m_shaderPerObject->bind();
    m_shaderPerObject->setUniformValue("projection", projection);
    m_shaderPerObject->setUniformValue("view", view);
    m_shaderPerObject->setUniformValue("lightDir", QVector3D(-0.45f, -0.8f, -0.6f));
    m_shaderPerObject->setUniformValue("camPos", m_camera.getCameraPos());

    QOpenGLVertexArrayObject::Binder binder(&m_cubeVAO);

    const int n = instanceCount();
    for (int i = 0; i < n; ++i)
    {
        // 用缓存好的 location，避免把字符串查找的开销算进对比里
        m_shaderPerObject->setUniformValue(m_locModel, m_models[i]);
        m_shaderPerObject->setUniformValue(m_locColor, m_colors[i]);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }

    m_shaderPerObject->release();
    m_drawCalls = n;
}

void Advanced_Data::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}

void Advanced_Data::paintGL()
{
    glClearColor(0.07f, 0.08f, 0.10f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (m_needRebuild)
    {
        rebuildModels();
        uploadColors(); // 配色只在规模变化时传一次
        m_needRebuild = false;
    }

    if (m_animate)
    {
        m_time += m_animTimer.restart() / 1000.0f;
        rebuildModels();
    }
    else
    {
        m_animTimer.restart();
    }

    QMatrix4x4 projection;
    projection.perspective(m_camera.getFov(), width() * 1.0f / height(), 0.1f, 200.0f);
    const QMatrix4x4 view = m_camera.getViewMatrix();

    m_submitTimer.start();

    if (m_strategy == BatchInstanced)
    {
        uploadBatch();
        drawBatch(projection, view);
    }
    else
    {
        uploadPerObject();
        drawPerObject(projection, view);
    }

    const double ms = m_submitTimer.nsecsElapsed() / 1.0e6;
    m_submitMs = m_submitMs * 0.85 + ms * 0.15; // 简单指数平滑，读数不至于一直跳

    // FPS 与统计面板：每 300ms 刷一次，别每帧都动 UI
    ++m_frameCounter;
    const qint64 now = m_frameTimer.elapsed();
    if (now - m_lastStatUpdate >= 300)
    {
        m_fps = m_frameCounter * 1000.0 / static_cast<double>(now - m_lastStatUpdate);
        m_frameCounter = 0;
        m_lastStatUpdate = now;
        refreshStatsLabel();
    }
}

void Advanced_Data::refreshStatsLabel()
{
    if (m_label_stats == nullptr)
    {
        return;
    }

    const int n = instanceCount();
    const double kb = m_uploadedBytes / 1024.0;

    QString text;
    text += QString("立方体：%1 个（%2×%2）\n").arg(n).arg(m_gridSize);
    text += QString("drawcall：%1 次 / 帧\n").arg(m_drawCalls);
    text += QString("矩阵上传：%1 次，%2 KB\n").arg(m_uploadCalls).arg(kb, 0, 'f', 1);
    text += QString("CPU 提交：%1 ms\n").arg(m_submitMs, 0, 'f', 3);
    text += QString("FPS：%1").arg(m_fps, 0, 'f', 1);

    m_label_stats->setText(text);
}

bool Advanced_Data::event(QEvent *e)
{
    m_camera.handle(e);
    return QWidget::event(e);
}

QWidget *Advanced_Data::createControlPanel()
{
    QWidget *panel = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(panel);

    QLabel *hint = new QLabel("同一块大缓冲，两种提交方式：\n"
                              "批处理 = 1 次 glBufferSubData + 1 次 drawcall\n"
                              "逐物体 = 每个立方体各 1 次上传 + 1 次 drawcall",
                              panel);
    hint->setWordWrap(true);
    layout->addWidget(hint);

    layout->addWidget(new QLabel("绘制策略：", panel));
    m_combo_strategy = new QComboBox(panel);
    m_combo_strategy->addItem("批处理（实例化数组）");
    m_combo_strategy->addItem("逐物体（多次提交）");
    m_combo_strategy->setCurrentIndex(m_strategy == BatchInstanced ? 0 : 1);
    layout->addWidget(m_combo_strategy);
    connect(m_combo_strategy, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &Advanced_Data::onStrategyChanged);

    m_slider_grid = new SliderWithLabel("网格规模 N：", 3, 16, 1, m_gridSize, panel, 0, 0);
    layout->addWidget(m_slider_grid);
    connect(m_slider_grid, SIGNAL(slider_valueChanged(int)), this, SLOT(onSliderValueChanged()));

    m_cb_animate = new QCheckBox("旋转动画（每帧重算矩阵）", panel);
    m_cb_animate->setChecked(m_animate);
    layout->addWidget(m_cb_animate);
    connect(m_cb_animate, &QCheckBox::stateChanged, this, &Advanced_Data::onAnimateChanged);

    m_label_stats = new QLabel(panel);
    m_label_stats->setTextInteractionFlags(Qt::TextSelectableByMouse);
    layout->addWidget(m_label_stats);

    QSpacerItem *verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum,
                                                  QSizePolicy::Policy::Expanding);
    layout->addItem(verticalSpacer);

    refreshStatsLabel();
    return panel;
}

void Advanced_Data::onStrategyChanged(int index)
{
    m_strategy = (index == 0) ? BatchInstanced : PerObject;
    update();
}

void Advanced_Data::onAnimateChanged(int state)
{
    m_animate = (state == Qt::Checked);
    if (m_animate)
    {
        m_animTimer.restart();
    }
    update();
}

void Advanced_Data::onSliderValueChanged()
{
    if (m_slider_grid == nullptr)
    {
        return;
    }

    const int value = static_cast<int>(std::lround(m_slider_grid->getValue()));
    const int clamped = std::clamp(value, 3, 16);
    if (clamped != m_gridSize)
    {
        m_gridSize = clamped;
        m_needRebuild = true;
        update();
    }
}
