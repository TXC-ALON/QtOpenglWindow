#include "GLWidget.h"
#include <QtWidgets>
#include "Utils_Widget.h"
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
    QStringList buttomlist = {"pb_Point Mode", "pb_Wireframe Mode", "pb_Fill Mode"};
    QStringList buttom_name_list = {"Point Mode", "Wireframe Mode", "Fill Mode"};
    QList<QPushButton *> DrawMode_buttons;
    QWidget *control_draw = createButtomsControl(this, buttomlist, buttom_name_list, DrawMode_buttons);
    connect(DrawMode_buttons[0], &QPushButton::clicked, this, [this]()
            { this->setDrawMode(DrawMode::PointMode); });
    connect(DrawMode_buttons[1], &QPushButton::clicked, this, [this]()
            { this->setDrawMode(DrawMode::WireframeMode); });
    connect(DrawMode_buttons[2], &QPushButton::clicked, this, [this]()
            { this->setDrawMode(DrawMode::FillMode); });
}

void GLWidget::initializeGL()
{
    custom_initializeGL();
}

void GLWidget::resizeGL(int w, int h)
{
    custom_resizeGL(w, h);
}
void GLWidget::paintGL()
{
    custom_paintGL();
}
void GLWidget::custom_initializeGL()
{
}
void GLWidget::custom_resizeGL(int w, int h)
{
}
void GLWidget::custom_paintGL()
{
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
