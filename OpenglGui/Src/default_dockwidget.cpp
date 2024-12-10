#include "TO_REPLACE.h"
#include <QToolBox>
#include <iostream>
#include <QLabel>
#include <Manager.h>

// #include "Transformations.h"

TO_REPLACE::TO_REPLACE(QWidget *parent)
    : glDockWidget(parent)
{
    setupWidget(this);
}

TO_REPLACE::~TO_REPLACE()
{
}
void TO_REPLACE::initDockWidget()
{
    DockWidgetName = "TO_REPLACE";
    buttomlist = {""};
    buttom_name_list = {""};
}
void TO_REPLACE::setupWidget(QWidget *widget)
{
    initDockWidget();
    create_tool_example(widget);
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}
void TO_REPLACE::setupWidgetLayoutAndStyle(QWidget *widget)
{
}
void TO_REPLACE::connectSignals(QWidget *widget)
{
    // connect(example_buttoms[0], &QPushButton::clicked, this, &TO_REPLACE::pb_Transformations_clicked);
}
// void TO_REPLACE::pb_Transformations_clicked()
//{
//  std::cout << "pb_Transformations_clicked" << std::endl;
//  pTransformations = new Transformations(Manager::get_instance()->mainWindow);
//  Manager::get_instance()->setGLwidget(pTransformations);
//// refresh_tool_control(pTransformations);//如果有控件,刷新控件
//}
