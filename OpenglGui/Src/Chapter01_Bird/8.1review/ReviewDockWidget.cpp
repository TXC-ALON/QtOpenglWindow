#include "ReviewDockWidget.h"
#include <QToolBox>
#include <iostream>
#include <QLabel>
#include <Manager.h>
#include "Review_glsl.h"
ReviewDockWidget::ReviewDockWidget(QWidget *parent)
    : glDockWidget(parent)
{
    setupWidget(this);
}

ReviewDockWidget::~ReviewDockWidget()
{
}
void ReviewDockWidget::initDockWidget()
{
    DockWidgetName = "ReviewDockWidget";
    buttomlist = {"pb_Review_GLSL"};
    buttom_name_list = {"Review_GLSL"};
}
void ReviewDockWidget::setupWidget(QWidget *widget)
{
    initDockWidget();
    create_tool_example(widget);
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}
void ReviewDockWidget::setupWidgetLayoutAndStyle(QWidget *widget)
{
}
void ReviewDockWidget::connectSignals(QWidget *widget)
{
    connect(example_buttoms[0], &QPushButton::clicked, this, &ReviewDockWidget::pb_Review_GLSL_clicked);
}
void ReviewDockWidget::pb_Review_GLSL_clicked()
{
    std::cout << "pb_Review_GLSL_clicked" << std::endl;
    pReview_GLSL = new Review_GLSL(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pReview_GLSL);
    // refresh_tool_control(pReview_GLSL);//如果有控件,刷新控件
}
