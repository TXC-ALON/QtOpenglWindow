#include "HelloTriangleDockWidget.h"
#include <QToolBox>
#include <iostream>
#include <QLabel>
#include <Manager.h>
HelloTriangleDockWidget::HelloTriangleDockWidget(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::hellotriangle)
{
    ui->setupUi(this);
    setupWidget(this);
}

HelloTriangleDockWidget::~HelloTriangleDockWidget()
{
}
void HelloTriangleDockWidget::setupWidget(QWidget *widget)
{
    // addToolBoxWithButtons();
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}
void HelloTriangleDockWidget::setupWidgetLayoutAndStyle(QWidget *widget)
{
}
void HelloTriangleDockWidget::connectSignals(QWidget *widget)
{
    connect(ui->pb_hello_triangle, &QPushButton::clicked, Manager::get_instance(), &Manager::hello_triangle);
    connect(ui->pb_hello_triangle_index, &QPushButton::clicked, Manager::get_instance(), &Manager::hello_triangle_index);
    connect(ui->pb_hello_triangle_exercise1, &QPushButton::clicked, Manager::get_instance(), &Manager::hello_triangle_exersice1);
    connect(ui->pb_hello_triangle_exercise2, &QPushButton::clicked, Manager::get_instance(), &Manager::hello_triangle_exersice2);
    connect(ui->pb_hello_triangle_exercise3, &QPushButton::clicked, Manager::get_instance(), &Manager::hello_triangle_exersice3);
}
