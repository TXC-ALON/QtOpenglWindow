#include "PBR_DockWidget.h"

#include <QToolBox>
#include <QLabel>
#include <iostream>

#include <Manager.h>

#include "PBR_Lighting.h"
#include "PBR_IBL_Diffuse.h"
#include "PBR_IBL_Specular.h"

PBR_DockWidget::PBR_DockWidget(QWidget *parent)
    : glDockWidget(parent)
{
    setupWidget(this);
}

PBR_DockWidget::~PBR_DockWidget()
{
}

void PBR_DockWidget::initDockWidget()
{
    DockWidgetName = "PBR_DockWidget";
    button_list = {"pb_PBR_Lighting", "pb_PBR_IBL_Diffuse", "pb_PBR_IBL_Specular"};
    button_name_list = {"6.2 PBR 光照", "6.3.1 漫反射辐照度", "6.3.2 镜面 IBL"};
}

void PBR_DockWidget::setupWidget(QWidget *widget)
{
    initDockWidget();
    create_tool_example(widget);
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}

void PBR_DockWidget::setupWidgetLayoutAndStyle(QWidget *widget)
{
}

void PBR_DockWidget::connectSignals(QWidget *widget)
{
    connect(example_buttoms[0], &QPushButton::clicked, this, &PBR_DockWidget::pb_PBR_Lighting_clicked);
    connect(example_buttoms[1], &QPushButton::clicked, this, &PBR_DockWidget::pb_PBR_IBL_Diffuse_clicked);
    connect(example_buttoms[2], &QPushButton::clicked, this, &PBR_DockWidget::pb_PBR_IBL_Specular_clicked);
}

void PBR_DockWidget::pb_PBR_Lighting_clicked()
{
    std::cout << "pb_PBR_Lighting_clicked" << std::endl;
    pPBR_Lighting = new PBR_Lighting(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pPBR_Lighting);
    refresh_tool_control(pPBR_Lighting);
}

void PBR_DockWidget::pb_PBR_IBL_Diffuse_clicked()
{
    std::cout << "pb_PBR_IBL_Diffuse_clicked" << std::endl;
    pPBR_IBL_Diffuse = new PBR_IBL_Diffuse(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pPBR_IBL_Diffuse);
    refresh_tool_control(pPBR_IBL_Diffuse);
}

void PBR_DockWidget::pb_PBR_IBL_Specular_clicked()
{
    std::cout << "pb_PBR_IBL_Specular_clicked" << std::endl;
    pPBR_IBL_Specular = new PBR_IBL_Specular(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pPBR_IBL_Specular);
    refresh_tool_control(pPBR_IBL_Specular);
}
