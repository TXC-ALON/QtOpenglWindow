#pragma once
#include <QDockWidget>
#include <QPushButton>
#include <QVBoxLayout>

#include <QObject>
#include "glDockWidget.h"
#include "HelloTriangle.h"
#include "HelloTriangleIndexed.h"
#include "HelloTriangleExercise1.h"
#include "HelloTriangleExercise2.h"
#include "HelloTriangleExercise3.h"

class HelloTriangleDockWidget : public glDockWidget
{
    Q_OBJECT
public:
    HelloTriangleDockWidget(QWidget *parent = nullptr);
    ~HelloTriangleDockWidget();

private:
    void initDockWidget();
    void setupWidget(QWidget *widget);
    void setupWidgetLayoutAndStyle(QWidget *widget);
    void connectSignals(QWidget *widget);

private:
public:
    // void create_tool_example(QWidget *widget);
    void refresh_tool_control(GLWidget *widget) {};
    HelloTriangle *pHelloTriangle = nullptr;
    HelloTriangleIndexed *pHelloTriangleIndexed = nullptr;
    HelloTriangleExercise1 *pHelloTriangleExercise1 = nullptr;
    HelloTriangleExercise2 *pHelloTriangleExercise2 = nullptr;
    HelloTriangleExercise3 *pHelloTriangleExercise3 = nullptr;

public slots:
    void pb_HelloTriangle_clicked();
    void pb_HelloTriangleIndexed_clicked();
    void pb_HelloTriangleExercise1_clicked();
    void pb_HelloTriangleExercise2_clicked();
    void pb_HelloTriangleExercise3_clicked();
};
