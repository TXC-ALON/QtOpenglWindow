
#include "Anti_aliasing_offscreen.h"
Anti_aliasing_offscreen::Anti_aliasing_offscreen(QWidget *parent)
    : GLWidget(parent),
      cubeVBO(QOpenGLBuffer::VertexBuffer),
      m_camera(this)
{
    QSurfaceFormat format = this->format();
    qDebug() << "Samples:" << format.samples();
}
Anti_aliasing_offscreen::~Anti_aliasing_offscreen()
{
    makeCurrent();
    cubeVAO.destroy();
    cubeVBO.destroy();
    quadVAO.destroy();
    quadVBO.destroy();
    doneCurrent();
}

void Anti_aliasing_offscreen::initializeGL()
{
    if (!context())
    {
        qCritical() << "Cant't get OpenGL contex";
        close();
        return;
    }
    initializeOpenGLFunctions();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);

    // shader初始化
    {
        m_shader = std::make_unique<ShaderUtil>(":/Resources/shaders/04_Advanced/09_Anti_aliasing/anti_aliasing_offscreen.vert",
                                                ":/Resources/shaders/04_Advanced/09_Anti_aliasing/anti_aliasing_offscreen.frag");
        m_screenshader = std::make_unique<ShaderUtil>(":/Resources/shaders/04_Advanced/09_Anti_aliasing/aa_post.vert",
                                                      ":/Resources/shaders/04_Advanced/09_Anti_aliasing/aa_post.frag");
        if (!m_shader->isLinked())
        {
            qDebug() << "ERROR::SHADER:: Shader program failed to link!";
            qDebug() << m_shader->log();
        }
        if (!m_screenshader->isLinked())
        {
            qDebug() << "ERROR::SHADER:: Screen shader program failed to link!";
            qDebug() << m_screenshader->log();
        }
    }

    // set up vertex data (and buffer(s)) and configure vertex attributes
    GLfloat cubeVertices[] = {
        -0.5f, -0.5f, -0.5f,
        0.5f, -0.5f, -0.5f,
        0.5f, 0.5f, -0.5f,
        0.5f, 0.5f, -0.5f,
        -0.5f, 0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,

        -0.5f, -0.5f, 0.5f,
        0.5f, -0.5f, 0.5f,
        0.5f, 0.5f, 0.5f,
        0.5f, 0.5f, 0.5f,
        -0.5f, 0.5f, 0.5f,
        -0.5f, -0.5f, 0.5f,

        -0.5f, 0.5f, 0.5f,
        -0.5f, 0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,
        -0.5f, -0.5f, 0.5f,
        -0.5f, 0.5f, 0.5f,

        0.5f, 0.5f, 0.5f,
        0.5f, 0.5f, -0.5f,
        0.5f, -0.5f, -0.5f,
        0.5f, -0.5f, -0.5f,
        0.5f, -0.5f, 0.5f,
        0.5f, 0.5f, 0.5f,

        -0.5f, -0.5f, -0.5f,
        0.5f, -0.5f, -0.5f,
        0.5f, -0.5f, 0.5f,
        0.5f, -0.5f, 0.5f,
        -0.5f, -0.5f, 0.5f,
        -0.5f, -0.5f, -0.5f,

        -0.5f, 0.5f, -0.5f,
        0.5f, 0.5f, -0.5f,
        0.5f, 0.5f, 0.5f,
        0.5f, 0.5f, 0.5f,
        -0.5f, 0.5f, 0.5f,
        -0.5f, 0.5f, -0.5f};
    GLfloat quadVertices[] = {// vertex attributes for a quad that fills the entire screen in Normalized Device Coordinates.
                              // positions   // texCoords
                              -1.0f, 1.0f, 0.0f, 1.0f,
                              -1.0f, -1.0f, 0.0f, 0.0f,
                              1.0f, -1.0f, 1.0f, 0.0f,

                              -1.0f, 1.0f, 0.0f, 1.0f,
                              1.0f, -1.0f, 1.0f, 0.0f,
                              1.0f, 1.0f, 1.0f, 1.0f};

    // 设置立方体VAO和VBO
    cubeVAO.create();
    cubeVAO.bind();
    cubeVBO.create();
    cubeVBO.bind();
    cubeVBO.allocate(cubeVertices, sizeof(cubeVertices));
    m_shader->setAttributeBuffer(0, GL_FLOAT, 0, 3, 3 * sizeof(GLfloat));
    m_shader->enableAttributeArray(0);
    cubeVAO.release();

    // 设置屏幕四边形VAO和VBO
    quadVAO.create();
    quadVAO.bind();
    quadVBO.create();
    quadVBO.bind();
    quadVBO.allocate(quadVertices, sizeof(quadVertices));
    m_screenshader->setAttributeBuffer(0, GL_FLOAT, 0, 2, 4 * sizeof(GLfloat));
    m_screenshader->enableAttributeArray(0);
    m_screenshader->setAttributeBuffer(1, GL_FLOAT, 2 * sizeof(GLfloat), 2, 4 * sizeof(GLfloat));
    m_screenshader->enableAttributeArray(1);
    quadVAO.release();

    // 创建多重采样 FBO
    QOpenGLFramebufferObjectFormat multisampleFormat;
    multisampleFormat.setAttachment(QOpenGLFramebufferObject::CombinedDepthStencil);
    multisampleFormat.setSamples(4); // 设置多重采样级别
    m_multisampleFBO = std::make_unique<QOpenGLFramebufferObject>(this->size(), multisampleFormat);

    if (!m_multisampleFBO->isValid())
    {
        qDebug() << "ERROR::FRAMEBUFFER:: Multisample framebuffer is not complete!";
    }

    // 创建中间 FBO，用于后处理
    m_intermediateFBO = std::make_unique<QOpenGLFramebufferObject>(this->size(), QOpenGLFramebufferObject::NoAttachment);

    if (!m_intermediateFBO->isValid())
    {
        qDebug() << "ERROR::FRAMEBUFFER:: Intermediate framebuffer is not complete!";
    }
    // 相机类初始化
    m_camera.init();
}

void Anti_aliasing_offscreen::resizeGL(int w, int h)
{
    // 调整视口大小
    glViewport(0, 0, w, h);

    QOpenGLFramebufferObjectFormat format;
    format.setAttachment(QOpenGLFramebufferObject::CombinedDepthStencil);
    format.setSamples(4);
    m_multisampleFBO.reset(new QOpenGLFramebufferObject(w, h, format));
    m_intermediateFBO.reset(new QOpenGLFramebufferObject(w, h, QOpenGLFramebufferObject::NoAttachment));
}

void Anti_aliasing_offscreen::paintGL()
{
    // 1. 绘制到多重采样 FBO
    m_multisampleFBO->bind();
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.1f, 0.1f, 0.5f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    m_shader->bind();
    m_model.setToIdentity();
    m_model.rotate(-45, QVector3D(1, 1, 0));
    m_projection.setToIdentity();
    m_projection.perspective(m_camera.getFov(), 1.0 * width() / height(), 0.1, 100.0);
    m_shader->setUniformValue("projection", m_projection);
    m_shader->setUniformValue("view", m_camera.getViewMatrix());
    m_shader->setUniformValue("model", m_model);

    cubeVAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, 36);
    cubeVAO.release();
    m_shader->release();
    m_multisampleFBO->release();

    // 2. 将多重采样 FBO 的内容复制到普通 FBO
    glBindFramebuffer(GL_READ_FRAMEBUFFER, m_multisampleFBO->handle());
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, m_intermediateFBO->handle());
    glBlitFramebuffer(0, 0, width(), height(), 0, 0, width(), height(), GL_COLOR_BUFFER_BIT, GL_LINEAR);
    GLuint defaultFBO = QOpenGLContext::currentContext()->defaultFramebufferObject();
    glBindFramebuffer(GL_FRAMEBUFFER, defaultFBO);

    // 3. 绘制屏幕四边形
    glDisable(GL_DEPTH_TEST);
    m_screenshader->bind();
    m_screenshader->setUniformValue("screenTexture", 0);

    quadVAO.bind();
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_intermediateFBO->texture());
    glDrawArrays(GL_TRIANGLES, 0, 6);
    quadVAO.release();
    m_screenshader->release();

    // GLuint defaultFBO = QOpenGLContext::currentContext()->defaultFramebufferObject();
    // qDebug() << "defaultFBO is " << defaultFBO;
    // glBindFramebuffer(GL_FRAMEBUFFER, defaultFBO);
    // glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    // glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // // draw scene as normal
    // m_shader->bind();
    // // MVP
    // m_model.setToIdentity();
    // m_model.rotate(-45, QVector3D(1, 1, 0));
    // m_projection.setToIdentity();
    // m_projection.perspective(m_camera.getFov(), 1.0 * width() / height(), 0.1, 100.0);
    // m_shader->setUniformValue("projection", m_projection);
    // m_shader->setUniformValue("view", m_camera.getViewMatrix());
    // m_shader->setUniformValue("model", m_model);

    // // cubes
    // cubeVAO.bind();
    // glDrawArrays(GL_TRIANGLES, 0, 6 * 6);
    // cubeVAO.release();
}

bool Anti_aliasing_offscreen::event(QEvent *e)
{
    m_camera.handle(e);
    return QWidget::event(e);
}
