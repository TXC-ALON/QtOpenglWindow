#ifndef DEBUG_OUTPUT_H
#define DEBUG_OUTPUT_H

#include "glWidget.h"
#include "ShaderUtil.h"

#include <QElapsedTimer>
#include <QVector3D>
#include <memory>

class QLabel;
class QPlainTextEdit;
class QCheckBox;

// 7.1 调试输出：用 KHR_debug 回调把驱动产生的错误直接抓到界面上
// 驱动不支持 KHR_debug 时回退成每帧 glGetError 轮询，保证示例在任何机器上都有东西可看
class DebugOutput : public GLWidget
{
    Q_OBJECT
public:
    Q_INVOKABLE DebugOutput(QWidget *parent = nullptr);
    ~DebugOutput();

protected:
    virtual void initializeGL() override;
    virtual void resizeGL(int w, int h) override;
    virtual void paintGL() override;

public:
    QWidget *createControlPanel() override;

signals:
    void initialized();

private:
    void drawScene();
    void appendLog(const QString &text, const QString &color);
    void applySeverityFilter();
    void updateStatusLabel();
    void pollGlError();

private slots:
    void onMessageLogged(const QOpenGLDebugMessage &message);
    void onTriggerInvalidEnum();
    void onTriggerInvalidValue();
    void onInsertMessage();
    void onClearLog();
    void onLoggingToggled(int state);
    void onPollToggled(int state);
    void onSeverityChanged();

private:
    std::unique_ptr<ShaderUtil> m_shader;
    QOpenGLVertexArrayObject m_vao;
    QOpenGLBuffer m_vbo;

    QOpenGLDebugLogger *m_logger = nullptr;
    bool m_loggerAvailable = false;
    QString m_statusText = "调试回调：尚未初始化";

    // 面板控件：createControlPanel 可能晚于 initializeGL 执行，所以要判空
    QPlainTextEdit *m_log = nullptr;
    QLabel *m_statusLabel = nullptr;
    QCheckBox *m_cb_logging = nullptr;
    QCheckBox *m_cb_poll = nullptr;
    QCheckBox *m_cb_high = nullptr;
    QCheckBox *m_cb_medium = nullptr;
    QCheckBox *m_cb_low = nullptr;

    bool m_pollGlError = false;
    QElapsedTimer m_time;
};

#endif // DEBUG_OUTPUT_H
