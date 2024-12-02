#include "CoordinateSystemsDockWidget.h"
#include <QToolBox>
#include <iostream>
#include <QLabel>
CoordinateSystemsDockWidget::CoordinateSystemsDockWidget(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::CoordinateSystemsDockWidget)
{
    ui->setupUi(this);
    setupWidget(this);
}

CoordinateSystemsDockWidget::~CoordinateSystemsDockWidget()
{
}
void CoordinateSystemsDockWidget::setupWidget(QWidget *widget)
{
    // addToolBoxWithButtons();
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}
void CoordinateSystemsDockWidget::setupWidgetLayoutAndStyle(QWidget *widget)
{
}
void CoordinateSystemsDockWidget::connectSignals(QWidget *widget)
{
    connect(ui->pb_CoordinateSystems, &QPushButton::clicked, Manager::get_instance(), &Manager::coordinatesystems);
    connect(ui->pb_CoordinateSystemsDepth, &QPushButton::clicked, Manager::get_instance(), &Manager::coordinatesystems_depth);
    connect(ui->pb_CoordinateSystemsExercise, &QPushButton::clicked, Manager::get_instance(), &Manager::coordinatesystems_exercise);


}
