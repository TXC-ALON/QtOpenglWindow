
#include "Blending_sort.h"

Blending_sort::Blending_sort(QWidget *parent) : GLWidget(parent)
{
    // 构造函数内容
}

Blending_sort::~Blending_sort()
{
    // 析构函数内容
}

void Blending_sort::initializeGL()
{
    // 初始化OpenGL内容
}

void Blending_sort::resizeGL(int w, int h)
{
    // 调整视图大小
}

void Blending_sort::paintGL()
{
    // 绘制OpenGL内容
}

bool Blending_sort::event(QEvent *e)
{
    // 事件处理
    return GLWidget::event(e);
}

QWidget *Blending_sort::createControlPanel()
{
    // 创建控制面板
    return nullptr;
}
