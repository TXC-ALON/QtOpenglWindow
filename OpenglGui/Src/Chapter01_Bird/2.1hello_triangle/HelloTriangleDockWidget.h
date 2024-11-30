#pragma once
#include <QDockWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <Example_DockWidget.h>
#include <Manager.h>
#include <QObject>
#include <ui_hellotriangle.h>
namespace Ui
{
    class hellotriangle;
}
class HelloTriangleDockWidget : public QWidget
{
    Q_OBJECT
public:
    HelloTriangleDockWidget(QWidget *parent = nullptr);
    ~HelloTriangleDockWidget();

private:
    void setupWidget(QWidget *widget);
    void setupWidgetLayoutAndStyle(QWidget *widget);
    void connectSignals(QWidget *widget);

public:
    Ui::hellotriangle *ui;
};
