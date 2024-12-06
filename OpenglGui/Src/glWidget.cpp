#include "GLWidget.h"
#include <QtWidgets>

GLWidget::GLWidget(QWidget *parent) : QOpenGLWidget(parent), currentDrawMode(FillMode)

{
    setFocusPolicy(Qt::StrongFocus);
}

GLWidget::~GLWidget()
{
}

void GLWidget::applyDrawMode()
{
    switch (currentDrawMode)
    {
    case PointMode:
        // 设置点的大小为5.0像素
        glPointSize(5.0f);         // 这里的值可以根据需要调整
        glEnable(GL_POINT_SMOOTH); // 启用点平滑
        glPolygonMode(GL_FRONT_AND_BACK, GL_POINT);
        break;
    case WireframeMode:
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        break;
    case FillMode:
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        break;
    }
}
void GLWidget::setDrawMode(DrawMode mode)
{
    if (currentDrawMode != mode)
    {
        qDebug() << "setDrawMode is " << mode;
        currentDrawMode = mode;
        update(); // Trigger repaint
    }
}
void GLWidget::createDrawModeControl()
{
    QPushButton *pointButton = new QPushButton("Point Mode", this);
    QPushButton *wireframeButton = new QPushButton("Wireframe Mode", this);
    QPushButton *fillButton = new QPushButton("Fill Mode", this);
    // 创建一个垂直布局
    pointButton->setGeometry(10, 10, 120, 30);
    wireframeButton->setGeometry(10, 50, 120, 30);
    fillButton->setGeometry(10, 90, 120, 30);

    connect(pointButton, &QPushButton::clicked, this, [this]()
            { this->setDrawMode(DrawMode::PointMode); });
    connect(wireframeButton, &QPushButton::clicked, this, [this]()
            { this->setDrawMode(DrawMode::WireframeMode); });
    connect(fillButton, &QPushButton::clicked, this, [this]()
            { this->setDrawMode(DrawMode::FillMode); });
}
void GLWidget::init_paintGL()
{
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    applyDrawMode();
}

void GLWidget::end_paintGL()
{
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}
