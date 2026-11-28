#include "TextRendering.h"
#include "GeometryUtil.h"

#include <ColorButton.h>
#include <QFont>
#include <QImage>
#include <QLabel>
#include <QSignalBlocker>
#include <QVBoxLayout>

namespace
{
const QString kTitle = QStringLiteral("LearnOpenGL · 文本渲染");
const QString kSubtitle = QStringLiteral("7.2 Text Rendering — QFont 图集 + 屏幕空间四边形");
const QString kStatusTemplate = QStringLiteral("FPS 120.0  |  图集 512×512  |  字形 128");
const QString kLatin = QStringLiteral("ABCDEFG abcdefg 0123456789 !@#$%^&*()");
const QString kMixed = QStringLiteral("中文 / English / 混排测试：你好，OpenGL！");
const QString kHint = QStringLiteral("拖动右侧面板可以换字号、缩放和颜色");

// 图集要提前烘焙所有会用到的字符，这里把示例文案和可打印 ASCII 拼起来
QString buildCharset()
{
    QString charset;
    for (int c = 32; c < 127; ++c)
    {
        charset.append(QChar(c));
    }
    charset += kTitle;
    charset += kSubtitle;
    charset += kStatusTemplate;
    charset += kLatin;
    charset += kMixed;
    charset += kHint;
    return charset;
}

} // namespace

TextRendering::TextRendering(QWidget *parent)
    : GLWidget(parent),
      m_camera(this)
{
    m_camera.setCameraPos(QVector3D(0.0f, 0.0f, 4.2f));
    m_frameTimer.start();
}

TextRendering::~TextRendering()
{
    makeCurrent();

    if (m_text)
    {
        m_text->destroy(this);
    }
    m_text.reset();

    m_sphereVBO.destroy();
    m_sphereVAO.destroy();
    m_marble.reset();
    m_textShader.reset();
    m_sceneShader.reset();

    doneCurrent();
}

void TextRendering::initializeGL()
{
    initializeOpenGLFunctions();

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    m_sceneShader = std::make_unique<ShaderUtil>(":/Resources/shaders/07_InPractice/02_Text/scene.vs",
                                                 ":/Resources/shaders/07_InPractice/02_Text/scene.fs");
    m_textShader = std::make_unique<ShaderUtil>(":/Resources/shaders/07_InPractice/02_Text/text.vs",
                                                ":/Resources/shaders/07_InPractice/02_Text/text.fs");

    m_marble = std::make_unique<QOpenGLTexture>(QImage(":/Resources/textures/marble.jpg").mirrored());
    m_marble->setWrapMode(QOpenGLTexture::Repeat);
    m_marble->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
    m_marble->setMagnificationFilter(QOpenGLTexture::Linear);

    {
        std::vector<float> vertices = GeometryUtil::createSphere(1.0f, 64, 32);
        m_sphereVertexCount = static_cast<int>(vertices.size() / 8);

        m_sphereVAO.create();
        m_sphereVAO.bind();

        m_sphereVBO.create();
        m_sphereVBO.bind();
        m_sphereVBO.allocate(vertices.data(), static_cast<int>(vertices.size() * sizeof(float)));

        m_sceneShader->bind();
        m_sceneShader->enableAttributeArray(0);
        m_sceneShader->setAttributeBuffer(0, GL_FLOAT, 0, 3, 8 * sizeof(float));
        m_sceneShader->enableAttributeArray(1);
        m_sceneShader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 3, 8 * sizeof(float));
        m_sceneShader->enableAttributeArray(2);
        m_sceneShader->setAttributeBuffer(2, GL_FLOAT, 6 * sizeof(float), 2, 8 * sizeof(float));
        m_sceneShader->release();

        m_sphereVAO.release();
    }

    m_sceneShader->bind();
    m_sceneShader->setUniformValue("marbleTexture", 0);
    m_sceneShader->release();

    m_text = std::make_unique<TextRenderer>();

    // initializeGL 时上下文已经 current，直接烘焙即可，别再 makeCurrent/doneCurrent
    rebuildAtlas();
}

void TextRendering::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}

void TextRendering::paintGL()
{
    const int viewportWidth = static_cast<int>(width() * devicePixelRatioF());
    const int viewportHeight = static_cast<int>(height() * devicePixelRatioF());

    glViewport(0, 0, viewportWidth, viewportHeight);
    glClearColor(0.055f, 0.065f, 0.085f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (m_showScene)
    {
        drawScene(viewportWidth, viewportHeight);
    }

    drawHud(viewportWidth, viewportHeight);
    updateFps();
}

void TextRendering::drawScene(int viewportWidth, int viewportHeight)
{
    glEnable(GL_DEPTH_TEST);

    QMatrix4x4 projection;
    projection.perspective(m_camera.getFov(),
                           static_cast<float>(viewportWidth) / static_cast<float>(viewportHeight),
                           0.1f, 100.0f);
    QMatrix4x4 view = m_camera.getViewMatrix();

    QMatrix4x4 model;
    model.rotate(m_frameTimer.elapsed() / 1000.0f * 22.0f, QVector3D(0.35f, 1.0f, 0.15f));

    m_sceneShader->bind();
    m_sceneShader->setUniformValue("projection", projection);
    m_sceneShader->setUniformValue("view", view);
    m_sceneShader->setUniformValue("model", model);
    m_sceneShader->setUniformValue("normalMatrix", model.normalMatrix());
    m_sceneShader->setUniformValue("lightDir", QVector3D(-0.45f, -0.8f, -0.6f));

    m_marble->bind(0);
    m_sphereVAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, m_sphereVertexCount);
    m_sphereVAO.release();
    m_marble->release(0);

    m_sceneShader->release();
}

void TextRendering::drawHud(int viewportWidth, int viewportHeight)
{
    if (!m_text || !m_text->isValid() || !m_textShader)
    {
        return;
    }

    // 文字画在最上层：关掉深度测试，靠混合叠在场景上
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    const float left = 40.0f;
    const float topMargin = 40.0f;
    float baseline = topMargin;

    auto drawLine = [&](const QString &text, float scale, const QVector3D &color, float gap) {
        baseline += m_text->ascent() * scale;
        m_text->draw(this, *m_textShader, text, left, baseline, scale, color, viewportWidth, viewportHeight);
        baseline += (m_text->lineHeight() - m_text->ascent()) * scale + gap;
    };

    drawLine(kTitle, m_textScale * 1.8f, m_textColor, 10.0f);
    drawLine(kSubtitle, m_textScale * 0.85f, QVector3D(0.68f, 0.72f, 0.80f), 16.0f);

    const QString status = QStringLiteral("FPS %1  |  图集 %2×%3  |  字形 %4")
                               .arg(static_cast<double>(m_fps), 0, 'f', 1)
                               .arg(m_text->atlasWidth())
                               .arg(m_text->atlasHeight())
                               .arg(m_text->glyphCount());
    drawLine(status, m_textScale * 0.8f, QVector3D(0.45f, 0.85f, 0.62f), 18.0f);

    drawLine(kLatin, m_textScale * 0.95f, QVector3D(0.88f, 0.90f, 0.94f), 8.0f);
    drawLine(kMixed, m_textScale * 0.95f, m_textColor, 8.0f);

    // 底部提示
    m_text->draw(this, *m_textShader, kHint, left,
                 viewportHeight - 30.0f, m_textScale * 0.75f,
                 QVector3D(0.55f, 0.58f, 0.65f), viewportWidth, viewportHeight);

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}

void TextRendering::updateFps()
{
    ++m_frameCount;
    const qint64 now = m_frameTimer.elapsed();
    if (now - m_lastFpsTime >= 500)
    {
        const qint64 elapsed = now - m_lastFpsTime;
        if (elapsed > 0)
        {
            m_fps = static_cast<float>(m_frameCount * 1000.0 / elapsed);
        }
        m_frameCount = 0;
        m_lastFpsTime = now;
    }
}

bool TextRendering::event(QEvent *e)
{
    m_camera.handle(e);
    return QWidget::event(e);
}

QWidget *TextRendering::createControlPanel()
{
    QWidget *panel = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(panel);

    QLabel *hint = new QLabel("文字用 QFont 烘焙成字形图集，\n再按字符逐个画四边形叠在 3D 场景上。", panel);
    hint->setWordWrap(true);
    layout->addWidget(hint);

    QLabel *sizeLabel = new QLabel("图集字号（改动会重烘焙）：", panel);
    layout->addWidget(sizeLabel);

    m_combo_size = new QComboBox(panel);
    m_combo_size->addItem("32 px", 32);
    m_combo_size->addItem("48 px", 48);
    m_combo_size->addItem("64 px", 64);
    m_combo_size->addItem("80 px", 80);
    {
        const QSignalBlocker blocker(m_combo_size);
        m_combo_size->setCurrentIndex(1);
    }
    layout->addWidget(m_combo_size);

    m_slider_scale = new SliderWithLabel("文本缩放:", 0.5, 2.0, 0.05, m_textScale, panel, 0, 2);
    layout->addWidget(m_slider_scale);

    m_colorButton = new ColorButton("文字颜色", QVector3D(255, 255, 255), panel);
    layout->addWidget(m_colorButton);

    m_cb_scene = new QCheckBox("显示 3D 场景", panel);
    m_cb_scene->setChecked(m_showScene);
    layout->addWidget(m_cb_scene);

    QSpacerItem *verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
    layout->addItem(verticalSpacer);

    connect(m_combo_size, &QComboBox::currentIndexChanged, this, &TextRendering::onAtlasSizeChanged);
    connect(m_slider_scale, SIGNAL(slider_valueChanged(int)), this, SLOT(onTextScaleChanged()));
    connect(m_colorButton, &ColorButton::color_changed, this, &TextRendering::onTextColorChanged);
    connect(m_cb_scene, &QCheckBox::stateChanged, this, &TextRendering::onShowSceneChanged);

    return panel;
}

void TextRendering::rebuildAtlas()
{
    QFont font(QStringLiteral("Microsoft YaHei"));
    font.setPixelSize(m_atlasPixelSize);

    if (!m_text->build(this, font, buildCharset()))
    {
        qWarning() << "TextRendering: 字形图集构建失败";
    }
}

void TextRendering::onAtlasSizeChanged(int index)
{
    if (!m_combo_size || !m_text)
    {
        return;
    }

    m_atlasPixelSize = m_combo_size->itemData(index).toInt();

    makeCurrent();
    rebuildAtlas();
    doneCurrent();

    update();
}

void TextRendering::onTextScaleChanged()
{
    if (m_slider_scale)
    {
        m_textScale = static_cast<float>(m_slider_scale->getValue());
        update();
    }
}

void TextRendering::onTextColorChanged()
{
    if (m_colorButton)
    {
        m_textColor = m_colorButton->getColor();
        update();
    }
}

void TextRendering::onShowSceneChanged(int state)
{
    m_showScene = (state == Qt::Checked);
    update();
}
