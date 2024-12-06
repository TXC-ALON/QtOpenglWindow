#include "Review_glsl.h"

Review_GLSL::Review_GLSL(QWidget *parent)
    : GLWidget(parent),
      m_VBO(QOpenGLBuffer::VertexBuffer),
      m_angleSelf(0.0f), m_angleOrbit(0.0f)

{
    connect(&m_timer, &QTimer::timeout, this, &Review_GLSL::updateAngles);
    m_timer.start(16); // 每秒大约60次更新}
}

Review_GLSL::~Review_GLSL()
{
    makeCurrent();

    m_VAO.destroy();
    m_VAO_origin.destroy();
    m_VBO.destroy();
    m_VBO_origin.destroy();

    doneCurrent();
}

void Review_GLSL::initializeGL()
{
    if (!context())
    {
        qCritical() << "Cant't get OpenGL contex";
        close();
        return;
    }
    initializeOpenGLFunctions();
    m_cameraPos = QVector3D(0.0f, 0.0f, -25.0f); // 摄像机沿Z轴向后移动5个单位
    // shader初始化
    {
        bool result = true;
        result = m_program.addShaderFromSourceFile(QOpenGLShader::Vertex, ":/Resources/shaders/01_08_review/review_glsl.vert");
        if (!result)
        {
            qDebug() << m_program.log();
        }
        result = m_program.addShaderFromSourceFile(QOpenGLShader::Fragment, ":/Resources/shaders/01_08_review/review_glsl.frag");
        if (!result)
        {
            qDebug() << m_program.log();
        }
        result = m_program.link();
        if (!result)
        {
            qDebug() << m_program.log();
        }
    }
    //
    {
        // 2D triangle
        GLfloat vertices[] = {
            0.268f, 1.0f, 0.0f, // left
            3.732f, 1.0f, 0.0f, // right
            2.0f, 4.0f, 0.0f    // top
        };
        // QVector2D vertices[3] = {
        //     center + QVector2D(sideLength / 2.0f, -height / 3.0f),
        //     center + QVector2D(-sideLength / 2.0f, -height / 3.0f),
        //     center + QVector2D(0.0f, height * 2.0f / 3.0f)};
        // 1. 绑定顶点数组对象
        m_VAO.create();
        m_VAO.bind();
        // 2. 把顶点数组复制到缓冲中供OpenGL使用
        m_VBO.create();
        m_VBO.bind();
        // 将顶点数据分配到VBO中，第一个参数为数据指针，第二个参数为数据的字节长度
        m_VBO.allocate(vertices, sizeof(vertices));
        // 3. 设置顶点属性指针
        m_program.setAttributeBuffer(0, GL_FLOAT, 0, 3, sizeof(GLfloat) * 3);
        m_program.enableAttributeArray(0);
    }

    {
        GLfloat oringin[] = {
            0.0f, 0.0, 0.0f,
            1.0f, 0.0, 0.0f};
        m_VAO_origin.create();
        m_VAO_origin.bind();
        m_VBO_origin.create();
        m_VBO_origin.bind();
        m_VBO_origin.allocate(oringin, sizeof(oringin));
        m_program.setAttributeBuffer(0, GL_FLOAT, 0, 3, sizeof(GLfloat) * 3);
        m_program.enableAttributeArray(0);
    }
}

void Review_GLSL::resizeGL(int w, int h)
{
    qDebug() << "w is" << w << ",h is" << h;
    glViewport(0, 0, w, h);
    projection.setToIdentity();
    projection.perspective(45.0f, w / static_cast<float>(h ? h : 1), 0.1f, 100.0f);
}

void Review_GLSL::paintGL()
{
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    m_program.bind();

    // QMatrix4x4 view;
    // view.scale(0.2);
    // m_program.setUniformValue("view", view);

    QMatrix4x4 view;
    view.lookAt(m_cameraPos, QVector3D(0.0f, 0.0f, 0.0f), QVector3D(0.0f, 1.0f, 0.0f));
    view = projection * view;
    // 使用最新的投影矩阵
    // m_program.setUniformValue("projection", m_projection);
    m_program.setUniformValue("view", view);

    QMatrix4x4 model;
    // 计算自转矩阵 (绕Z轴顺时针旋转)
    model.translate(center.x(), center.y());   // 移动到中心点
    model.rotate(-m_angleSelf, 0, 0, 1);       // 绕自身中心顺时针旋转
    model.translate(-center.x(), -center.y()); // 移回原点
    m_program.setUniformValue("model", model);

    QMatrix4x4 transform;
    transform.rotate(m_angleOrbit, 0, 0, 1); // 逆时针旋转
    m_program.setUniformValue("transform", transform);

    m_VAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, 3);
    m_VAO_origin.bind();
    glPointSize(15.0f);        // 这里的值可以根据需要调整
    glEnable(GL_POINT_SMOOTH); // 启用点平滑
    glDrawArrays(GL_POINTS, 0, 2);
    m_program.release();
}

void Review_GLSL::updateAngles()
{
    m_angleSelf += 1.0f;  // 每帧增加1度
    m_angleOrbit += 0.5f; // 每帧增加0.5度
    if (m_angleSelf >= 360.0f)
        m_angleSelf -= 360.0f;
    if (m_angleOrbit >= 360.0f)
        m_angleOrbit -= 360.0f;
    update(); // 触发重绘
}
