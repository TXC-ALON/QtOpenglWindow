#pragma once
#include <QDockWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QObject>
// #include <ui_CoordinateSystemsDockWidget.h>
#include "CoordinateSystems.h"
#include "CoordinateSystemsDepth.h"
#include "CoordinateSystemsExercise.h"
#include "glDockWidget.h"
namespace Ui
{
    class CoordinateSystemsDockWidget;
}
class CoordinateSystemsDockWidget : public glDockWidget
{
    Q_OBJECT
public:
    CoordinateSystemsDockWidget(QWidget *parent = nullptr);
    ~CoordinateSystemsDockWidget();
    QVBoxLayout *controlLayout;   // 用于保存 tool_control 的布局
    void clearControlLayout();    // 清除 controlLayout 中的所有控件
    void setupDepthControls();    // 设置深度控制相关的控件
    void setupExerciseControls(); // 设置练习控制相关的控件
private:
    void setupWidget(QWidget *widget);
    void setupWidgetLayoutAndStyle(QWidget *widget);
    void connectSignals(QWidget *widget);

public:
    CoordinateSystems *pCoordinateSystems = nullptr;
    CoordinateSystemsDepth *pCoordinateSystemsDepth = nullptr;
    CoordinateSystemsExercise *pCoordinateSystemsExercise = nullptr;
    void create_tool_example(QWidget *widget);
    void refresh_tool_control(GLWidget *widget);
private slots:
    void pb_CoordinateSystems_clicked();
    void pb_CoordinateSystemsDepth_clicked();
    void pb_CoordinateSystemsExercise_clicked();

public:
    Ui::CoordinateSystemsDockWidget *ui;
};
