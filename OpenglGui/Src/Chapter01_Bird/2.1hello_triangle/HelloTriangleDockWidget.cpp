#include "HelloTriangleDockWidget.h"
#include <QToolBox>
#include <iostream>
#include <QLabel>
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
    QObject::connect(ui->pb_hello_triangle, &QPushButton::clicked, Manager::get_instance(), &Manager::hellotriangle);
    // connect(ui->pb_hello_triangle_index, &QPushButton::clicked, this, &Manager::hello_triangle_index);
    // connect(ui->pb_hello_triangle_exersice1, &QPushButton::clicked, this, &Manager::hello_triangle_exersice1);
    // connect(ui->pb_hello_triangle_exersice2, &QPushButton::clicked, this, &Manager::hello_triangle_exersice2);
    // connect(ui->pb_hello_triangle_exersice3, &QPushButton::clicked, this, &Manager::hello_triangle_exersice3);
}
