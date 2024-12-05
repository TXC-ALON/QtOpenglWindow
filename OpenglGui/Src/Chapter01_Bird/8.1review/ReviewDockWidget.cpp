#include "ReviewDockWidget.h"
#include <QToolBox>
#include <iostream>
#include <QLabel>
#include <Manager.h>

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
    buttomlist = {""};
    buttom_name_list = {""};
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
    // connect(example_buttoms[0], &QPushButton::clicked, this, &ReviewDockWidget::pb_Transformations_clicked);
}
// void ReviewDockWidget::pb_Transformations_clicked()
// {
//     std::cout << "pb_Transformations_clicked" << std::endl;
//     pTransformations = new Transformations(Manager::get_instance()->mainWindow);
//     Manager::get_instance()->setGLwidget(pTransformations);
//     refresh_tool_control(pTransformations);//如果有控件,刷新控件
//}
