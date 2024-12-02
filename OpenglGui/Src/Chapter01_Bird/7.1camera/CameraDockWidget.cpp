#include "CameraDockWidget.h"
#include <QToolBox>
#include <iostream>
#include <QLabel>
#include <Manager.h>

CameraDockWidget::CameraDockWidget(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::CameraDockWidget)
{
    ui->setupUi(this);
    setupWidget(this);
}

CameraDockWidget::~CameraDockWidget()
{
}
void CameraDockWidget::setupWidget(QWidget *widget)
{
    // addToolBoxWithButtons();
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}
void CameraDockWidget::setupWidgetLayoutAndStyle(QWidget *widget)
{
}
void CameraDockWidget::connectSignals(QWidget *widget)
{
    connect(ui->pb_CameraCircle, &QPushButton::clicked, Manager::get_instance(), &Manager::camera_circle);
    connect(ui->pb_CameraInteract, &QPushButton::clicked, Manager::get_instance(), &Manager::camera_interact);
    connect(ui->pb_CameraClass, &QPushButton::clicked, Manager::get_instance(), &Manager::camera_class);
}
