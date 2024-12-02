#include "ShadersDockWidget.h"
#include <QToolBox>
#include <iostream>
#include <QLabel>
ShadersDockWidget::ShadersDockWidget(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::helloshaders)
{
    ui->setupUi(this);
    setupWidget(this);
}

ShadersDockWidget::~ShadersDockWidget()
{
}
void ShadersDockWidget::setupWidget(QWidget *widget)
{
    // addToolBoxWithButtons();
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}
void ShadersDockWidget::setupWidgetLayoutAndStyle(QWidget *widget)
{
}
void ShadersDockWidget::connectSignals(QWidget *widget)
{
    connect(ui->pb_shaders_interpolation, &QPushButton::clicked, Manager::get_instance(), &Manager::shaders_interpolation);
}
