#include "GLWidget.h"
#include <QtWidgets>

GLWidget::GLWidget(QWidget *parent) : QOpenGLWidget(parent),
                                      depthTestingEnabled(true),
                                      wireframeModeEnabled(false)
{
    setFocusPolicy(Qt::StrongFocus);
}

GLWidget::~GLWidget()
{
}

void GLWidget::setDepthTesting(bool enable)
{
    depthTestingEnabled = enable;
    if (depthTestingEnabled)
    {
        glEnable(GL_DEPTH_TEST);
    }
    else
    {
        glDisable(GL_DEPTH_TEST);
    }
}

void GLWidget::setWireframeMode(bool enable)
{
    wireframeModeEnabled = enable;
    update();
}