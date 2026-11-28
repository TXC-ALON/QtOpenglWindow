#include "InPractice_DockWidget.h"

#include <QToolBox>
#include <QLabel>
#include <iostream>

#include <Manager.h>

#include "DebugOutput.h"
#include "TextRendering.h"

InPractice_DockWidget::InPractice_DockWidget(QWidget *parent)
    : glDockWidget(parent)
{
    setupWidget(this);
}

InPractice_DockWidget::~InPractice_DockWidget()
{
}

void InPractice_DockWidget::initDockWidget()
{
    DockWidgetName = "InPractice_DockWidget";
    button_list = {"pb_DebugOutput", "pb_TextRendering"};
    button_name_list = {"7.1 调试输出", "7.2 文本渲染"};
}

void InPractice_DockWidget::setupWidget(QWidget *widget)
{
    initDockWidget();
    create_tool_example(widget);
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}

void InPractice_DockWidget::setupWidgetLayoutAndStyle(QWidget *widget)
{
}

void InPractice_DockWidget::connectSignals(QWidget *widget)
{
    connect(example_buttoms[0], &QPushButton::clicked, this, &InPractice_DockWidget::pb_DebugOutput_clicked);
    connect(example_buttoms[1], &QPushButton::clicked, this, &InPractice_DockWidget::pb_TextRendering_clicked);
}

void InPractice_DockWidget::pb_DebugOutput_clicked()
{
    std::cout << "pb_DebugOutput_clicked" << std::endl;
    pDebugOutput = new DebugOutput(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pDebugOutput);
    refresh_tool_control(pDebugOutput);
}

void InPractice_DockWidget::pb_TextRendering_clicked()
{
    std::cout << "pb_TextRendering_clicked" << std::endl;
    pTextRendering = new TextRendering(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pTextRendering);
    refresh_tool_control(pTextRendering);
}
