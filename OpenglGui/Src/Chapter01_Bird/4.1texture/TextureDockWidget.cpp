#include "TextureDockWidget.h"
#include <QToolBox>
#include <iostream>
#include <QLabel>
#include <Manager.h>

TextureDockWidget::TextureDockWidget(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::texture)
{
    ui->setupUi(this);
    setupWidget(this);
}

TextureDockWidget::~TextureDockWidget()
{
}
void TextureDockWidget::setupWidget(QWidget *widget)
{
    // addToolBoxWithButtons();
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}
void TextureDockWidget::setupWidgetLayoutAndStyle(QWidget *widget)
{
}
void TextureDockWidget::connectSignals(QWidget *widget)
{
    connect(ui->pb_Texture, &QPushButton::clicked, Manager::get_instance(), &Manager::texture);
    connect(ui->pb_Texture_exercise1, &QPushButton::clicked, Manager::get_instance(), &Manager::texture_exercise1);
    connect(ui->pb_Texture_exercise2, &QPushButton::clicked, Manager::get_instance(), &Manager::texture_exercise2);
    connect(ui->pb_Texture_exercise3, &QPushButton::clicked, Manager::get_instance(), &Manager::texture_exercise3);
    connect(ui->pb_Texture_exercise4, &QPushButton::clicked, Manager::get_instance(), &Manager::texture_exercise4);
    // connect(ui->pb_shaders_interpolation, &QPushButton::clicked, Manager::get_instance(), &Manager::shaders_interpolation);
}
