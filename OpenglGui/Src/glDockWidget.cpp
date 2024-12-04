#include "glDockWidget.h"

glDockWidget::glDockWidget(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::glDockWidget)
{
    ui->setupUi(this);
    setupWidget(this);
}

glDockWidget::~glDockWidget()
{
}
void glDockWidget::setupWidget(QWidget *widget)
{
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}
void glDockWidget::setupWidgetLayoutAndStyle(QWidget *widget)
{
}