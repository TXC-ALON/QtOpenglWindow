#include "TransformationsDockWidget.h"
#include <QToolBox>
#include <iostream>
#include <QLabel>
#include <Manager.h>

TransformationsDockWidget::TransformationsDockWidget(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::TransformationsDockWidget)
{
    ui->setupUi(this);
    setupWidget(this);
}

TransformationsDockWidget::~TransformationsDockWidget()
{
}
void TransformationsDockWidget::setupWidget(QWidget *widget)
{
    // addToolBoxWithButtons();
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}
void TransformationsDockWidget::setupWidgetLayoutAndStyle(QWidget *widget)
{
}
void TransformationsDockWidget::connectSignals(QWidget *widget)
{
    connect(ui->pb_Transformations, &QPushButton::clicked, Manager::get_instance(), &Manager::transformations);
}
