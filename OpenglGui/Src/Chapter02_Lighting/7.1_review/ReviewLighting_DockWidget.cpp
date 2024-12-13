
#include "ReviewLighting_DockWidget.h"
#include <QToolBox>
#include <iostream>
#include <QLabel>
#include <Manager.h>
#include <QVBoxLayout>

#include "Basic_Colors.h"

ReviewLighting_DockWidget::ReviewLighting_DockWidget(QWidget *parent)
    : glDockWidget(parent)
{
    setupWidget(this);
}

ReviewLighting_DockWidget::~ReviewLighting_DockWidget()
{
}
void ReviewLighting_DockWidget::initDockWidget()
{
    DockWidgetName = "ReviewLighting_DockWidget";
    button_list = {"pb_Basic_Colors"};
    button_name_list = {"Basic_Colors"};
    // Initialize your dock widget here
}
void ReviewLighting_DockWidget::setupWidget(QWidget *widget)
{
    initDockWidget();
    create_tool_example(widget);
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}
void ReviewLighting_DockWidget::setupWidgetLayoutAndStyle(QWidget *widget)
{
    // Set up your widget layout and style here
}
void ReviewLighting_DockWidget::connectSignals(QWidget *widget)
{
    connect(example_buttoms[0], &QPushButton::clicked, this, &ReviewLighting_DockWidget::pb_Basic_Colors_clicked);
}

void ReviewLighting_DockWidget::pb_Basic_Colors_clicked()
{
    std::cout << "pb_Basic_Colors_clicked" << std::endl;
    pBasic_Colors = new Basic_Colors(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pBasic_Colors);
    refresh_tool_control(pBasic_Colors);
}
