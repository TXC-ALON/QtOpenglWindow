#pragma once
#include <QDockWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <Manager.h>
#include <QObject>
#include <ui_CameraDockWidget.h>


namespace Ui
{
    class  CameraDockWidget;
}
class CameraDockWidget : public QWidget
{
    Q_OBJECT
public:
    CameraDockWidget(QWidget *parent = nullptr);
    ~CameraDockWidget();

private:
    void setupWidget(QWidget *widget);
    void setupWidgetLayoutAndStyle(QWidget *widget);
    void connectSignals(QWidget *widget);

public:
    Ui::CameraDockWidget *ui;
};
