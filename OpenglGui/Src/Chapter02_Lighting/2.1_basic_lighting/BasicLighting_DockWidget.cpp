#include "BasicLighting_DockWidget.h"
#include <QToolBox>
#include <iostream>
#include <QLabel>
#include <Manager.h>
BasicLighting_DockWidget::BasicLighting_DockWidget(QWidget *parent)
    : glDockWidget(parent)
{
    setupWidget(this);
}

BasicLighting_DockWidget::~BasicLighting_DockWidget()
{
}
void BasicLighting_DockWidget::initDockWidget()
{
    DockWidgetName = "BasicLighting_DockWidget";
    buttomlist = {"pb_colors", "pb_basic_lighting_diffuse", "pb_basic_lighting_specular", "pb_basic_lighting_exercise1", "pb_basic_lighting_exercise3"};
    buttom_name_list = {"colors", "basic_lighting_diffuse", "basic_lighting_specular", "basic_lighting_exercise1", "basic_lighting_exercise3"};
}
void BasicLighting_DockWidget::setupWidget(QWidget *widget)
{
    initDockWidget();
    create_tool_example(widget);
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}
void BasicLighting_DockWidget::setupWidgetLayoutAndStyle(QWidget *widget)
{
}
void BasicLighting_DockWidget::connectSignals(QWidget *widget)
{
    // connect(example_buttoms[0], &QPushButton::clicked, this, &BasicLighting_DockWidget::pb_Transformations_clicked);
}
// void BasicLighting_DockWidget::pb_Transformations_clicked()
// {
// std::cout << "pb_Transformations_clicked" << std::endl;
// pTransformations = new Transformations(Manager::get_instance()->mainWindow);
// Manager::get_instance()->setGLwidget(pTransformations);
// refresh_tool_control(pTransformations);//如果有控件,刷新控件
// }
