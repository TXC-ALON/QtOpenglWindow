#include "CoordinateSystemsDockWidget.h"
#include <QToolBox>
#include <iostream>
#include <QLabel>
#include <Manager.h>
#include "CoordinateSystems.h"
#include "CoordinateSystemsDepth.h"
#include "CoordinateSystemsExercise.h"
CoordinateSystemsDockWidget::CoordinateSystemsDockWidget(QWidget *parent)
    : glDockWidget(parent)
{
    setupWidget(this);
}

CoordinateSystemsDockWidget::~CoordinateSystemsDockWidget()
{
}
void CoordinateSystemsDockWidget::initDockWidget()
{
    DockWidgetName = "CoordinateSystemsDockWidget";
    button_list = {"pb_CoordinateSystems", "pb_CoordinateSystemsDepth", "pb_CoordinateSystemsExercise"};
    button_name_list = {"CoordinateSystems", "CoordinateSystemsDepth", "CoordinateSystemsExercise"};
}
void CoordinateSystemsDockWidget::setupWidget(QWidget *widget)
{
    // addToolBoxWithButtons();
    initDockWidget();
    create_tool_example(widget);
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}
void CoordinateSystemsDockWidget::setupWidgetLayoutAndStyle(QWidget *widget)
{
}
void CoordinateSystemsDockWidget::connectSignals(QWidget *widget)
{
    // connect(ui->pb_CoordinateSystems, &QPushButton::clicked, Manager::get_instance(), &Manager::coordinatesystems);
    // connect(ui->pb_CoordinateSystemsDepth, &QPushButton::clicked, Manager::get_instance(), &Manager::coordinatesystems_depth);
    // connect(ui->pb_CoordinateSystemsExercise, &QPushButton::clicked, Manager::get_instance(), &Manager::coordinatesystems_exercise);
    connect(example_buttoms[0], &QPushButton::clicked, this, &CoordinateSystemsDockWidget::pb_CoordinateSystems_clicked);
    connect(example_buttoms[1], &QPushButton::clicked, this, &CoordinateSystemsDockWidget::pb_CoordinateSystemsDepth_clicked);
    connect(example_buttoms[2], &QPushButton::clicked, this, &CoordinateSystemsDockWidget::pb_CoordinateSystemsExercise_clicked);
}

// 说明：本类曾经把 glDockWidget::create_tool_example 整个复制覆盖了一份，
// 导致这里的示例按钮绕过了 ExampleRegistry（只显示英文原名）。
// 现在统一走基类实现，编号 / 中文标题 / 备注都由登记表提供。

void CoordinateSystemsDockWidget::pb_CoordinateSystems_clicked()
{
    std::cout << "pb_CoordinateSystems_clicked" << std::endl;
    pCoordinateSystems = new CoordinateSystems(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pCoordinateSystems);
}
void CoordinateSystemsDockWidget::pb_CoordinateSystemsDepth_clicked()
{
    std::cout << "on_pb_CoordinateSystemsDepth_clicked" << std::endl;
    pCoordinateSystemsDepth = new CoordinateSystemsDepth(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pCoordinateSystemsDepth);
    refresh_tool_control(pCoordinateSystemsDepth);
}

void CoordinateSystemsDockWidget::pb_CoordinateSystemsExercise_clicked()
{
    std::cout << "on_pb_CoordinateSystemsExercise_clicked" << std::endl;
    pCoordinateSystemsExercise = new CoordinateSystemsExercise(Manager::get_instance()->mainWindow);
    Manager::get_instance()->setGLwidget(pCoordinateSystemsExercise);
    refresh_tool_control(pCoordinateSystemsExercise);
}