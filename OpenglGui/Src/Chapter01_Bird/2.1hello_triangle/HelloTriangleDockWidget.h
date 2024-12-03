#pragma once
#include <QDockWidget>
#include <QPushButton>
#include <QVBoxLayout>

#include <QObject>
#include <ui_hellotriangle.h>
#include "HelloTriangle.h"
#include "HelloTriangleIndexed.h"
#include "HelloTriangleExercise1.h"
#include "HelloTriangleExercise2.h"
#include "HelloTriangleExercise3.h"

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
    HelloTriangle* pHelloTriangle = nullptr;
    HelloTriangleIndexed*  pHelloTriangleIndexed = nullptr;
    HelloTriangleExercise1*  pHelloTriangleExercise1 = nullptr;
    HelloTriangleExercise2*  pHelloTriangleExercise2 = nullptr;
    HelloTriangleExercise3*  pHelloTriangleExercise3 = nullptr;

public:
    Ui::hellotriangle *ui;
};
