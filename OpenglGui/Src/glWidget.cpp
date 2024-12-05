#include "GLWidget.h"
#include <QtWidgets>

GLWidget::GLWidget(QWidget *parent) : QOpenGLWidget(parent)

{
    setFocusPolicy(Qt::StrongFocus);
}

GLWidget::~GLWidget()
{
}
