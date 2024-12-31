
#include "AdvancedOpenGL_DockWidget.h"
#include <QToolBox>
#include <iostream>
#include <QLabel>
#include <Manager.h>
#include <QVBoxLayout>

#include "Depth_testng.h"
#include "Stencil_testing.h"
#include "Blending.h"
#include "Face_culling.h"
#include "Frame_buffers.h"
#include "Cubemaps.h"
#include "Advanced_Data.h"
#include "Advanced_GLSL.h"
#include "Geometry_Shader.h"
#include "Instancing.h"
#include "Anti_Aliasing.h"

AdvancedOpenGL_DockWidget::AdvancedOpenGL_DockWidget(QWidget *parent)
    : glDockWidget(parent)
{
    setupWidget(this);
}

AdvancedOpenGL_DockWidget::~AdvancedOpenGL_DockWidget()
{
}
void AdvancedOpenGL_DockWidget::initDockWidget()

{
    DockWidgetName = "AdvancedOpenGL_DockWidget";
    button_list = {"pb_Depth_testng", "pb_Stencil_testing", "pb_Blending", "pb_Face_culling", "pb_Frame_buffers", "pb_Cubemaps", "pb_Advanced_Data", "pb_Advanced_GLSL", "pb_Geometry_Shader", "pb_Instancing", "pb_Anti_Aliasing"};
    button_name_list = {"深度测试", "模板测试", "混合", "面剔除", "帧缓冲", "立方体贴图", "高级数据", "高级GLSL", "几何着色器", "实例化", "抗锯齿"};
    // button_name_list = {"Depth_testng", "Stencil_testing", "Blending", "Face_culling", "Frame_buffers", "Cubemaps", "Advanced_Data", "Advanced_GLSL", "Geometry_Shader", "Instancing", "Anti_Aliasing"};
    //  Initialize your dock widget here
}
void AdvancedOpenGL_DockWidget::setupWidget(QWidget *widget)
{
    initDockWidget();
    create_tool_example(widget);
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}
void AdvancedOpenGL_DockWidget::setupWidgetLayoutAndStyle(QWidget *widget)
{
    // Set up your widget layout and style here
}
void AdvancedOpenGL_DockWidget::connectSignals(QWidget *widget)
{
    connect(example_buttoms[0], &QPushButton::clicked, this, &AdvancedOpenGL_DockWidget::pb_Depth_testng_clicked);
    connect(example_buttoms[1], &QPushButton::clicked, this, &AdvancedOpenGL_DockWidget::pb_Stencil_testing_clicked);
    connect(example_buttoms[2], &QPushButton::clicked, this, &AdvancedOpenGL_DockWidget::pb_Blending_clicked);
    connect(example_buttoms[3], &QPushButton::clicked, this, &AdvancedOpenGL_DockWidget::pb_Face_culling_clicked);
    connect(example_buttoms[4], &QPushButton::clicked, this, &AdvancedOpenGL_DockWidget::pb_Frame_buffers_clicked);
    connect(example_buttoms[5], &QPushButton::clicked, this, &AdvancedOpenGL_DockWidget::pb_Cubemaps_clicked);
    connect(example_buttoms[6], &QPushButton::clicked, this, &AdvancedOpenGL_DockWidget::pb_Advanced_Data_clicked);
    connect(example_buttoms[7], &QPushButton::clicked, this, &AdvancedOpenGL_DockWidget::pb_Advanced_GLSL_clicked);
    connect(example_buttoms[8], &QPushButton::clicked, this, &AdvancedOpenGL_DockWidget::pb_Geometry_Shader_clicked);
    connect(example_buttoms[9], &QPushButton::clicked, this, &AdvancedOpenGL_DockWidget::pb_Instancing_clicked);
    connect(example_buttoms[10], &QPushButton::clicked, this, &AdvancedOpenGL_DockWidget::pb_Anti_Aliasing_clicked);
}

void AdvancedOpenGL_DockWidget::pb_Depth_testng_clicked()
{
    std::cout << "pb_Depth_testng_clicked" << std::endl;
    pDepth_testng = new Depth_testng(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pDepth_testng);
    // refresh_tool_control(pDepth_testng);
}

void AdvancedOpenGL_DockWidget::pb_Stencil_testing_clicked()
{
    std::cout << "pb_Stencil_testing_clicked" << std::endl;
    pStencil_testing = new Stencil_testing(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pStencil_testing);
    // refresh_tool_control(pStencil_testing);
}

void AdvancedOpenGL_DockWidget::pb_Blending_clicked()
{
    std::cout << "pb_Blending_clicked" << std::endl;
    pBlending = new Blending(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pBlending);
    // refresh_tool_control(pBlending);
}

void AdvancedOpenGL_DockWidget::pb_Face_culling_clicked()
{
    std::cout << "pb_Face_culling_clicked" << std::endl;
    pFace_culling = new Face_culling(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pFace_culling);
    // refresh_tool_control(pFace_culling);
}

void AdvancedOpenGL_DockWidget::pb_Frame_buffers_clicked()
{
    std::cout << "pb_Frame_buffers_clicked" << std::endl;
    pFrame_buffers = new Frame_buffers(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pFrame_buffers);
    // refresh_tool_control(pFrame_buffers);
}

void AdvancedOpenGL_DockWidget::pb_Cubemaps_clicked()
{
    std::cout << "pb_Cubemaps_clicked" << std::endl;
    pCubemaps = new Cubemaps(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pCubemaps);
    // refresh_tool_control(pCubemaps);
}

void AdvancedOpenGL_DockWidget::pb_Advanced_Data_clicked()
{
    std::cout << "pb_Advanced_Data_clicked" << std::endl;
    pAdvanced_Data = new Advanced_Data(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pAdvanced_Data);
    // refresh_tool_control(pAdvanced_Data);
}

void AdvancedOpenGL_DockWidget::pb_Advanced_GLSL_clicked()
{
    std::cout << "pb_Advanced_GLSL_clicked" << std::endl;
    pAdvanced_GLSL = new Advanced_GLSL(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pAdvanced_GLSL);
    // refresh_tool_control(pAdvanced_GLSL);
}

void AdvancedOpenGL_DockWidget::pb_Geometry_Shader_clicked()
{
    std::cout << "pb_Geometry_Shader_clicked" << std::endl;
    pGeometry_Shader = new Geometry_Shader(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pGeometry_Shader);
    // refresh_tool_control(pGeometry_Shader);
}

void AdvancedOpenGL_DockWidget::pb_Instancing_clicked()
{
    std::cout << "pb_Instancing_clicked" << std::endl;
    pInstancing = new Instancing(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pInstancing);
    // refresh_tool_control(pInstancing);
}

void AdvancedOpenGL_DockWidget::pb_Anti_Aliasing_clicked()
{
    std::cout << "pb_Anti_Aliasing_clicked" << std::endl;
    pAnti_Aliasing = new Anti_Aliasing(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pAnti_Aliasing);
    // refresh_tool_control(pAnti_Aliasing);
}
