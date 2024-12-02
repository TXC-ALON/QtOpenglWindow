#pragma once
#include <QDockWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <Manager.h>
#include <QObject>
#include <ui_CoordinateSystemsDockWidget.h>


namespace Ui
{
    class  CoordinateSystemsDockWidget;
}
class CoordinateSystemsDockWidget : public QWidget
{
    Q_OBJECT
public:
    CoordinateSystemsDockWidget(QWidget *parent = nullptr);
    ~CoordinateSystemsDockWidget();

private:
    void setupWidget(QWidget *widget);
    void setupWidgetLayoutAndStyle(QWidget *widget);
    void connectSignals(QWidget *widget);

public:
    Ui::CoordinateSystemsDockWidget *ui;
};
