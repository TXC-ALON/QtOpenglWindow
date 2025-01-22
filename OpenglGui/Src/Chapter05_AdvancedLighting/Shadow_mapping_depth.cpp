
#include "Shadow_mapping_depth.h"

Shadow_mapping_depth::Shadow_mapping_depth(QWidget *parent)
    : GLWidget(parent),
      m_camera(this),
      lightPos(-2.0f, 4.0f, -1.0f)
{
    ratio = devicePixelRatioF();
}

Shadow_mapping_depth::~Shadow_mapping_depth()
{
    makeCurrent();
    m_texture->destroy();
    doneCurrent();
}

void Shadow_mapping_depth::initializeGL()
{
    if (!context())
    {
        qCritical() << "Cant't get OpenGL contex";
        close();
        return;
    }
    initializeOpenGLFunctions();
    glEnable(GL_DEPTH_TEST);

    // shader初始化
    {
        simpleDepthShader = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/03_shadow_mapping/shadow_mapping_depth.vs",
                                                         ":/Resources/shaders/05_Advanced_Lighting/03_shadow_mapping/shadow_mapping_depth.fs");
        debugDepthQuad = std::make_unique<ShaderUtil>(":/Resources/shaders/05_Advanced_Lighting/03_shadow_mapping/debug_quad.vs",
                                                      ":/Resources/shaders/05_Advanced_Lighting/03_shadow_mapping/debug_quad_depth.fs");
    }
    //
    {
        GLfloat planeVertices[] = {
            // positions            // normals         // texcoords
            10.0f, -0.5f, 10.0f, 0.0f, 1.0f, 0.0f, 10.0f, 0.0f,
            -10.0f, -0.5f, 10.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
            -10.0f, -0.5f, -10.0f, 0.0f, 1.0f, 0.0f, 0.0f, 10.0f,

            10.0f, -0.5f, 10.0f, 0.0f, 1.0f, 0.0f, 10.0f, 0.0f,
            -10.0f, -0.5f, -10.0f, 0.0f, 1.0f, 0.0f, 0.0f, 10.0f,
            10.0f, -0.5f, -10.0f, 0.0f, 1.0f, 0.0f, 10.0f, 10.0f};
        m_planeVAO.create();
        m_planeVAO.bind();
        m_planeVBO.create();
        m_planeVBO.bind();
        m_planeVBO.allocate(planeVertices, sizeof(planeVertices));

        simpleDepthShader->enableAttributeArray(0);
        simpleDepthShader->setAttributeBuffer(0, GL_FLOAT, 0, 3, sizeof(GLfloat) * 8);
        simpleDepthShader->enableAttributeArray(1);
        simpleDepthShader->setAttributeBuffer(1, GL_FLOAT, sizeof(GLfloat) * 3, 3, sizeof(GLfloat) * 8);
        simpleDepthShader->enableAttributeArray(2);
        simpleDepthShader->setAttributeBuffer(2, GL_FLOAT, sizeof(GLfloat) * 6, 2, sizeof(GLfloat) * 8);
    }

    GLfloat cubevertices[] = {
        // back face
        -1.0f, -1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, // bottom-left
        1.0f, 1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,   // top-right
        1.0f, -1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f,  // bottom-right
        1.0f, 1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,   // top-right
        -1.0f, -1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, // bottom-left
        -1.0f, 1.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f,  // top-left
        // front face
        -1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, // bottom-left
        1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f,  // bottom-right
        1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,   // top-right
        1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,   // top-right
        -1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,  // top-left
        -1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, // bottom-left
        // left face
        -1.0f, 1.0f, 1.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,   // top-right
        -1.0f, 1.0f, -1.0f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,  // top-left
        -1.0f, -1.0f, -1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // bottom-left
        -1.0f, -1.0f, -1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // bottom-left
        -1.0f, -1.0f, 1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,  // bottom-right
        -1.0f, 1.0f, 1.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,   // top-right
        // right face
        1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,   // top-left
        1.0f, -1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // bottom-right
        1.0f, 1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,  // top-right
        1.0f, -1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // bottom-right
        1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,   // top-left
        1.0f, -1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,  // bottom-left
        // bottom face
        -1.0f, -1.0f, -1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, // top-right
        1.0f, -1.0f, -1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f,  // top-left
        1.0f, -1.0f, 1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,   // bottom-left
        1.0f, -1.0f, 1.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,   // bottom-left
        -1.0f, -1.0f, 1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,  // bottom-right
        -1.0f, -1.0f, -1.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, // top-right
        // top face
        -1.0f, 1.0f, -1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, // top-left
        1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,   // bottom-right
        1.0f, 1.0f, -1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f,  // top-right
        1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,   // bottom-right
        -1.0f, 1.0f, -1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, // top-left
        -1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f   // bottom-left
    };
    m_cubeVAO.create();
    m_cubeVAO.bind();
    m_cubeVBO.create();
    m_cubeVBO.bind();
    m_cubeVBO.allocate(cubevertices, sizeof(cubevertices));

    simpleDepthShader->enableAttributeArray(0);
    simpleDepthShader->setAttributeBuffer(0, GL_FLOAT, 0, 3, sizeof(GLfloat) * 8);
    simpleDepthShader->enableAttributeArray(1);
    simpleDepthShader->setAttributeBuffer(1, GL_FLOAT, sizeof(GLfloat) * 3, 3, sizeof(GLfloat) * 8);
    simpleDepthShader->enableAttributeArray(2);
    simpleDepthShader->setAttributeBuffer(2, GL_FLOAT, sizeof(GLfloat) * 6, 2, sizeof(GLfloat) * 8);

    GLfloat quadVertices[] = {
        // positions        // texture Coords
        -1.0f,
        1.0f,
        0.0f,
        0.0f,
        1.0f,
        -1.0f,
        -1.0f,
        0.0f,
        0.0f,
        0.0f,
        1.0f,
        1.0f,
        0.0f,
        1.0f,
        1.0f,
        1.0f,
        -1.0f,
        0.0f,
        1.0f,
        0.0f,
    };
    m_quadVAO.create();
    m_quadVAO.bind();
    m_quadVBO.create();
    m_quadVBO.bind();
    m_quadVBO.allocate(quadVertices, sizeof(quadVertices));

    debugDepthQuad->enableAttributeArray(0);
    debugDepthQuad->setAttributeBuffer(0, GL_FLOAT, 0, 3, sizeof(GLfloat) * 5);
    debugDepthQuad->enableAttributeArray(1);
    debugDepthQuad->setAttributeBuffer(1, GL_FLOAT, sizeof(GLfloat) * 3, 2, sizeof(GLfloat) * 5);

    // texture
    {
        m_texture = std::make_unique<QOpenGLTexture>(QImage(":/Resources/textures/wood.png").mirrored());
    }
    // FBO
    {
        depthMapFBO = std::make_unique<QOpenGLFramebufferObject>(SHADOW_WIDTH, SHADOW_HEIGHT, QOpenGLFramebufferObject::Depth);
        if (!depthMapFBO->isValid())
        {
            qCritical() << "Failed to create depth map FBO";
            return;
        }
    }
    debugDepthQuad->bind();
    debugDepthQuad->setUniformValue("depthMap", 0);

    // 相机类初始化
    m_camera.init();
}

void Shadow_mapping_depth::resizeGL(int w, int h)
{
    // glViewport(0, 0, w, h);
    glViewport(0, 0, w * ratio, h * ratio);
    depthMapFBO.reset(new QOpenGLFramebufferObject(w, h, QOpenGLFramebufferObject::Depth));
}

void Shadow_mapping_depth::paintGL()
{
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    QMatrix4x4 lightProjection, lightView, lightSpaceMatrix;

    float near_plane = 1.0f, far_plane = 7.5f;
    lightProjection.ortho(-10.0f, 10.0f, -10.0f, 10.0f, near_plane, far_plane);
    lightView.lookAt(lightPos, QVector3D(0.0, 0.0, 0.0), QVector3D(0.0, 1.0, 0.0));
    lightSpaceMatrix = lightProjection * lightView;

    // 生成shadow mapping 图
    glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
    depthMapFBO->bind();
    glEnable(GL_DEPTH_TEST);
    glClearColor(1, 0, 1, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    simpleDepthShader->bind();
    simpleDepthShader->setUniformValue("lightSpaceMatrix", lightSpaceMatrix);
    m_texture->bind();
    renderScene(simpleDepthShader);
    m_texture->release();
    depthMapFBO->release();
    saveDepthTextureToImage("fbotexture.png");
    // 显示shadow mapp 图
    glViewport(0, 0, width() * ratio, height() * ratio);
    glClearColor(0.1f, 0.1f, 0.6f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    debugDepthQuad->bind();
    m_quadVAO.bind();
    glBindTexture(GL_TEXTURE_2D, depthMapFBO->texture());
    debugDepthQuad->setUniformValue("depthMap", 0);
    debugDepthQuad->setUniformValue("near_plane", near_plane);
    debugDepthQuad->setUniformValue("far_plane", far_plane);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    m_quadVAO.release();
    // renderQuad( );
}

bool Shadow_mapping_depth::event(QEvent *e)
{
    m_camera.handle(e);
    return QWidget::event(e);
}

QWidget *Shadow_mapping_depth::createControlPanel()
{
    // 创建控制面板
    return nullptr;
}

void Shadow_mapping_depth::renderScene(std::unique_ptr<ShaderUtil> &shader)
{
    // floor
    QMatrix4x4 model;
    shader->setUniformValue("model", model);
    m_planeVAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, 6);
    m_planeVAO.release();

    // cubes
    model.setToIdentity();
    model.translate(QVector3D(0.0f, 1.5f, 0.0));
    model.scale(0.5);
    shader->setUniformValue("model", model);

    renderCube();
    model.setToIdentity();
    model.translate(QVector3D(2.0f, 0.0f, 1.0));
    model.scale(0.5);
    shader->setUniformValue("model", model);

    renderCube();
    model.setToIdentity();
    model.translate(QVector3D(-1.0f, 0.0f, 2.0));
    model.rotate(60.0f, QVector3D(1.0, 0.0, 1.0));
    model.scale(0.25);
    shader->setUniformValue("model", model);

    renderCube();
}

void Shadow_mapping_depth::renderCube()
{

    m_cubeVAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, 36);
    m_cubeVAO.release();
}

void Shadow_mapping_depth::renderQuad()
{

    m_quadVAO.bind();
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    m_quadVAO.release();
}

void Shadow_mapping_depth::saveDepthTextureToImage(const QString &filePath)
{
    makeCurrent(); // 确保当前 OpenGL 上下文正确

    // 获取 FBO 的深度纹理
    GLuint depthTexture = depthMapFBO->texture();

    // 绑定 FBO
    depthMapFBO->bind();

    // 读取深度纹理数据
    int width = depthMapFBO->width();
    int height = depthMapFBO->height();
    std::vector<float> depthData(width * height);
    glBindTexture(GL_TEXTURE_2D, depthTexture);
    glGetTexImage(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, GL_FLOAT, depthData.data());

    // 将深度数据转换为灰度图
    QImage image(width, height, QImage::Format_Grayscale8);
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            float depthValue = depthData[y * width + x];
            // 将深度值映射到 0-255 范围
            int grayValue = static_cast<int>(depthValue * 255.0f);
            image.setPixel(x, y, qRgb(grayValue, grayValue, grayValue));
        }
    }

    // 保存图片
    image.save(filePath);

    // 释放 FBO
    depthMapFBO->release();
    doneCurrent(); // 恢复 OpenGL 上下文
}
