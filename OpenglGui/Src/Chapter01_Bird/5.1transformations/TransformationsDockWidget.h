#pragma once
#include <QDockWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <Manager.h>
#include <QObject>
#include <ui_TransformationsDockWidget.h>


namespace Ui
{
    class  TransformationsDockWidget;
}
class TransformationsDockWidget : public QWidget
{
    Q_OBJECT
public:
    TransformationsDockWidget(QWidget *parent = nullptr);
    ~TransformationsDockWidget();

private:
    void setupWidget(QWidget *widget);
    void setupWidgetLayoutAndStyle(QWidget *widget);
    void connectSignals(QWidget *widget);

public:
    Ui::TransformationsDockWidget *ui;
};
