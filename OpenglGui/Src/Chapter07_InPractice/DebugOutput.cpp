#include "DebugOutput.h"
#include "GeometryUtil.h"

#include <QCheckBox>
#include <QFontDatabase>
#include <QHBoxLayout>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSignalBlocker>
#include <QTextCursor>
#include <QTime>
#include <QVBoxLayout>

namespace
{
QString severityName(QOpenGLDebugMessage::Severity severity)
{
    switch (severity)
    {
    case QOpenGLDebugMessage::HighSeverity:
        return "高";
    case QOpenGLDebugMessage::MediumSeverity:
        return "中";
    case QOpenGLDebugMessage::LowSeverity:
        return "低";
    case QOpenGLDebugMessage::NotificationSeverity:
        return "通知";
    default:
        return "未知";
    }
}

QString severityColor(QOpenGLDebugMessage::Severity severity)
{
    switch (severity)
    {
    case QOpenGLDebugMessage::HighSeverity:
        return "#ff6b6b";
    case QOpenGLDebugMessage::MediumSeverity:
        return "#ffd166";
    case QOpenGLDebugMessage::LowSeverity:
        return "#9aa5b1";
    case QOpenGLDebugMessage::NotificationSeverity:
        return "#6ec6ff";
    default:
        return "#d0d0d0";
    }
}

QString sourceName(QOpenGLDebugMessage::Source source)
{
    switch (source)
    {
    case QOpenGLDebugMessage::APISource:
        return "API";
    case QOpenGLDebugMessage::WindowSystemSource:
        return "WindowSystem";
    case QOpenGLDebugMessage::ShaderCompilerSource:
        return "ShaderCompiler";
    case QOpenGLDebugMessage::ThirdPartySource:
        return "ThirdParty";
    case QOpenGLDebugMessage::ApplicationSource:
        return "Application";
    case QOpenGLDebugMessage::OtherSource:
        return "Other";
    default:
        return "Invalid";
    }
}

QString typeName(QOpenGLDebugMessage::Type type)
{
    switch (type)
    {
    case QOpenGLDebugMessage::ErrorType:
        return "Error";
    case QOpenGLDebugMessage::DeprecatedBehaviorType:
        return "Deprecated";
    case QOpenGLDebugMessage::UndefinedBehaviorType:
        return "UndefinedBehavior";
    case QOpenGLDebugMessage::PortabilityType:
        return "Portability";
    case QOpenGLDebugMessage::PerformanceType:
        return "Performance";
    case QOpenGLDebugMessage::MarkerType:
        return "Marker";
    case QOpenGLDebugMessage::GroupPushType:
        return "GroupPush";
    case QOpenGLDebugMessage::GroupPopType:
        return "GroupPop";
    case QOpenGLDebugMessage::OtherType:
        return "Other";
    default:
        return "Invalid";
    }
}
} // namespace

DebugOutput::DebugOutput(QWidget *parent)
    : GLWidget(parent)
{
    // 7.1 需要真正的调试上下文，驱动才会把内部消息回调出来
    QSurfaceFormat format;
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setOption(QSurfaceFormat::DebugContext);
    setFormat(format);

    m_time.start();
}

DebugOutput::~DebugOutput()
{
    makeCurrent();

    if (m_logger)
    {
        m_logger->stopLogging();
        delete m_logger;
        m_logger = nullptr;
    }

    m_vao.destroy();
    m_vbo.destroy();
    m_shader.reset();

    doneCurrent();
}

void DebugOutput::initializeGL()
{
    initializeOpenGLFunctions();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    m_shader = std::make_unique<ShaderUtil>(":/Resources/shaders/07_InPractice/01_Debug/debug_cube.vs",
                                            ":/Resources/shaders/07_InPractice/01_Debug/debug_cube.fs");

    {
        std::vector<float> vertices = GeometryUtil::createCube(1.0f);

        m_vao.create();
        m_vao.bind();

        m_vbo.create();
        m_vbo.bind();
        m_vbo.allocate(vertices.data(), static_cast<int>(vertices.size() * sizeof(float)));

        m_shader->bind();
        m_shader->enableAttributeArray(0);
        m_shader->setAttributeBuffer(0, GL_FLOAT, 0, 3, 6 * sizeof(float));
        m_shader->enableAttributeArray(1);
        m_shader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 3, 6 * sizeof(float));

        m_vao.release();
    }

    // KHR_debug 回调：驱动支持时，错误/性能警告会带来源和 id 实时抛出来
    m_logger = new QOpenGLDebugLogger(this);
    const bool isDebugContext = context() && context()->format().testOption(QSurfaceFormat::DebugContext);
    if (m_logger->initialize())
    {
        m_loggerAvailable = true;
        connect(m_logger, &QOpenGLDebugLogger::messageLogged, this, &DebugOutput::onMessageLogged);
        m_logger->startLogging(QOpenGLDebugLogger::SynchronousLogging);

        if (isDebugContext)
        {
            m_statusText = "调试回调：已启用（KHR_debug + debug context，同步模式）";
        }
        else
        {
            // 没拿到调试上下文时驱动可能什么都不发，至少把 glGetError 打开兜底
            m_pollGlError = true;
            m_statusText = "调试回调：已初始化，但当前不是 debug context，已同时开启 glGetError";
        }
        applySeverityFilter();
    }
    else
    {
        m_loggerAvailable = false;
        // 没有 KHR_debug 就退回手动轮询，否则这个示例什么都看不到
        m_pollGlError = true;
        m_statusText = "调试回调：驱动不支持 KHR_debug，已回退到 glGetError 轮询";
    }

    updateStatusLabel();

    appendLog("调试输出已就绪，点击右侧按钮可以故意制造 GL 错误。", "#8ce99a");
}

void DebugOutput::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}

void DebugOutput::paintGL()
{
    glClearColor(0.08f, 0.09f, 0.11f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    drawScene();

    pollGlError();
}

void DebugOutput::drawScene()
{
    const float angle = m_time.elapsed() / 1000.0f * 30.0f;

    QMatrix4x4 projection;
    projection.perspective(45.0f, width() * 1.0f / height(), 0.1f, 100.0f);

    QMatrix4x4 view;
    view.translate(0.0f, 0.0f, -4.0f);

    QMatrix4x4 model;
    model.rotate(angle, QVector3D(0.6f, 1.0f, 0.2f));

    m_shader->bind();
    m_shader->setUniformValue("projection", projection);
    m_shader->setUniformValue("view", view);
    m_shader->setUniformValue("model", model);
    m_shader->setUniformValue("normalMatrix", model.normalMatrix());
    m_shader->setUniformValue("objectColor", QVector3D(0.55f, 0.72f, 0.95f));
    m_shader->setUniformValue("lightDir", QVector3D(-0.35f, -0.55f, -1.0f));
    m_shader->setUniformValue("lightColor", QVector3D(1.0f, 0.97f, 0.9f));

    m_vao.bind();
    glDrawArrays(GL_TRIANGLES, 0, 36);
    m_vao.release();

    m_shader->release();
}

QWidget *DebugOutput::createControlPanel()
{
    QWidget *panel = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(4, 4, 4, 4);
    layout->setSpacing(6);

    QLabel *hint = new QLabel("错误可以直接在回调里拿到来源、类型和 id；\n"
                              "没有 KHR_debug 的驱动会自动改用 glGetError。",
                              panel);
    hint->setWordWrap(true);
    layout->addWidget(hint);

    m_statusLabel = new QLabel(panel);
    m_statusLabel->setWordWrap(true);
    layout->addWidget(m_statusLabel);

    m_log = new QPlainTextEdit(panel);
    m_log->setReadOnly(true);
    m_log->setMinimumHeight(200);
    m_log->setMaximumBlockCount(200);
    m_log->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    layout->addWidget(m_log);

    QPushButton *btn_enum = new QPushButton("触发 GL_INVALID_ENUM", panel);
    QPushButton *btn_value = new QPushButton("触发 GL_INVALID_VALUE", panel);
    QPushButton *btn_insert = new QPushButton("插入自定义调试消息", panel);
    QPushButton *btn_clear = new QPushButton("清空日志", panel);
    layout->addWidget(btn_enum);
    layout->addWidget(btn_value);
    layout->addWidget(btn_insert);
    layout->addWidget(btn_clear);

    m_cb_logging = new QCheckBox("启用调试回调", panel);
    m_cb_logging->setChecked(m_loggerAvailable && m_logger && m_logger->isLogging());
    layout->addWidget(m_cb_logging);

    m_cb_poll = new QCheckBox("每帧 glGetError 轮询", panel);
    m_cb_poll->setChecked(m_pollGlError);
    layout->addWidget(m_cb_poll);

    QLabel *filterLabel = new QLabel("严重级别过滤：", panel);
    layout->addWidget(filterLabel);

    QHBoxLayout *filterLayout = new QHBoxLayout();
    m_cb_high = new QCheckBox("高", panel);
    m_cb_medium = new QCheckBox("中", panel);
    m_cb_low = new QCheckBox("低", panel);
    m_cb_high->setChecked(true);
    m_cb_medium->setChecked(true);
    m_cb_low->setChecked(true);
    filterLayout->addWidget(m_cb_high);
    filterLayout->addWidget(m_cb_medium);
    filterLayout->addWidget(m_cb_low);
    layout->addLayout(filterLayout);

    QSpacerItem *verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
    layout->addItem(verticalSpacer);

    connect(btn_enum, &QPushButton::clicked, this, &DebugOutput::onTriggerInvalidEnum);
    connect(btn_value, &QPushButton::clicked, this, &DebugOutput::onTriggerInvalidValue);
    connect(btn_insert, &QPushButton::clicked, this, &DebugOutput::onInsertMessage);
    connect(btn_clear, &QPushButton::clicked, this, &DebugOutput::onClearLog);
    connect(m_cb_logging, &QCheckBox::stateChanged, this, &DebugOutput::onLoggingToggled);
    connect(m_cb_poll, &QCheckBox::stateChanged, this, &DebugOutput::onPollToggled);
    connect(m_cb_high, &QCheckBox::stateChanged, this, &DebugOutput::onSeverityChanged);
    connect(m_cb_medium, &QCheckBox::stateChanged, this, &DebugOutput::onSeverityChanged);
    connect(m_cb_low, &QCheckBox::stateChanged, this, &DebugOutput::onSeverityChanged);

    updateStatusLabel();

    return panel;
}

void DebugOutput::onMessageLogged(const QOpenGLDebugMessage &message)
{
    QString text = QString("[%1] %2/%3  %4")
                       .arg(severityName(message.severity()),
                            sourceName(message.source()),
                            typeName(message.type()),
                            message.message());
    if (message.id() != 0)
    {
        text += QString("  (id=0x%1)").arg(message.id(), 4, 16, QChar('0'));
    }

    appendLog(text, severityColor(message.severity()));
}

void DebugOutput::onTriggerInvalidEnum()
{
    makeCurrent();
    // 核心模式里固定管线的 glEnable 目标全部失效，必定产生 GL_INVALID_ENUM
    glEnable(GL_TEXTURE_2D);
    const GLenum error = glGetError();
    doneCurrent();

    appendLog(QString("调用 glEnable(GL_TEXTURE_2D) 后 glGetError() = 0x%1")
                  .arg(error, 4, 16, QChar('0')),
              "#ffd166");
    update();
}

void DebugOutput::onTriggerInvalidValue()
{
    makeCurrent();
    // 线宽必须大于 0
    glLineWidth(-1.0f);
    const GLenum error = glGetError();
    doneCurrent();

    appendLog(QString("调用 glLineWidth(-1.0f) 后 glGetError() = 0x%1")
                  .arg(error, 4, 16, QChar('0')),
              "#ffd166");
    update();
}

void DebugOutput::onInsertMessage()
{
    if (!m_logger)
    {
        appendLog("调试回调用不了，没法插入消息。", "#ffd166");
        return;
    }

    static GLuint nextId = 1000;
    makeCurrent();
    m_logger->logMessage(QOpenGLDebugMessage::createApplicationMessage(
        QString("来自应用程序的自定义消息，演示 glDebugMessageInsert（id=%1）").arg(nextId),
        nextId++,
        QOpenGLDebugMessage::NotificationSeverity));
    doneCurrent();
}

void DebugOutput::onClearLog()
{
    if (m_log)
    {
        m_log->clear();
    }
}

void DebugOutput::onLoggingToggled(int state)
{
    if (!m_logger)
    {
        return;
    }

    makeCurrent();
    if (state == Qt::Checked)
    {
        m_logger->startLogging(QOpenGLDebugLogger::SynchronousLogging);
    }
    else
    {
        m_logger->stopLogging();
    }
    doneCurrent();

    updateStatusLabel();
}

void DebugOutput::onPollToggled(int state)
{
    m_pollGlError = (state == Qt::Checked);
}

void DebugOutput::onSeverityChanged()
{
    applySeverityFilter();
}

void DebugOutput::applySeverityFilter()
{
    if (!m_logger || !m_loggerAvailable)
    {
        return;
    }

    // 先全关，再按勾选逐个打开，等价于教程里的 glDebugMessageControl
    m_logger->disableMessages(QOpenGLDebugMessage::AnySource,
                              QOpenGLDebugMessage::AnyType,
                              QOpenGLDebugMessage::AnySeverity);

    if (!m_cb_high || m_cb_high->isChecked())
    {
        m_logger->enableMessages(QOpenGLDebugMessage::AnySource,
                                 QOpenGLDebugMessage::AnyType,
                                 QOpenGLDebugMessage::HighSeverity);
    }
    if (!m_cb_medium || m_cb_medium->isChecked())
    {
        m_logger->enableMessages(QOpenGLDebugMessage::AnySource,
                                 QOpenGLDebugMessage::AnyType,
                                 QOpenGLDebugMessage::MediumSeverity);
    }
    if (!m_cb_low || m_cb_low->isChecked())
    {
        m_logger->enableMessages(QOpenGLDebugMessage::AnySource,
                                 QOpenGLDebugMessage::AnyType,
                                 QOpenGLDebugMessage::LowSeverity);
    }

    // 应用自己插入的消息是通知级别，不管怎么过滤都让它显示出来
    m_logger->enableMessages(QOpenGLDebugMessage::AnySource,
                             QOpenGLDebugMessage::AnyType,
                             QOpenGLDebugMessage::NotificationSeverity);
}

void DebugOutput::updateStatusLabel()
{
    if (m_statusLabel)
    {
        QString status = m_statusText;
        if (m_loggerAvailable && m_logger)
        {
            status += m_logger->isLogging() ? "，当前正在记录" : "，当前已暂停";
        }
        m_statusLabel->setText(status);
    }

    if (m_cb_logging && m_loggerAvailable && m_logger)
    {
        const QSignalBlocker blocker(m_cb_logging);
        m_cb_logging->setChecked(m_logger->isLogging());
    }
    if (m_cb_poll)
    {
        const QSignalBlocker blocker(m_cb_poll);
        m_cb_poll->setChecked(m_pollGlError);
    }
}

void DebugOutput::appendLog(const QString &text, const QString &color)
{
    if (!m_log)
    {
        return;
    }

    const QString stamp = QTime::currentTime().toString("HH:mm:ss");
    m_log->appendHtml(QString("<span style=\"color:#6b7280\">%1</span> "
                              "<span style=\"color:%2\">%3</span>")
                          .arg(stamp, color, text.toHtmlEscaped()));
    m_log->moveCursor(QTextCursor::End);
}

void DebugOutput::pollGlError()
{
    if (!m_pollGlError)
    {
        return;
    }

    GLenum error = glGetError();
    int guard = 0;
    while (error != GL_NO_ERROR && guard++ < 8)
    {
        appendLog(QString("[glGetError] 错误码 0x%1").arg(error, 4, 16, QChar('0')), "#ffd166");
        error = glGetError();
    }
}
