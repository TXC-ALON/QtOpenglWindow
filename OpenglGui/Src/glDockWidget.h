#pragma once
#include <QObject>
#include <QWidget>
#include "glWidget.h"
#include "ui_glDockWidget.h"
namespace Ui
{
    class glDockWidget;
}
class glDockWidget : public QWidget
{
    Q_OBJECT
public:
    glDockWidget(QWidget *parent = nullptr);
    virtual ~glDockWidget();

public:
    virtual void create_tool_example(QWidget *widget) {};
    virtual void refresh_tool_control(GLWidget *widget) {};

private:
    virtual void setupWidget(QWidget *widget);
    virtual void setupWidgetLayoutAndStyle(QWidget *widget);
    virtual void connectSignals(QWidget *widget) {};
public slots:
public:
    Ui::glDockWidget *ui;
    std::vector<QPushButton *> example_buttoms;
};