#pragma once
#include <QDockWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <Example_DockWidget.h>
#include <Manager.h>
#include <QObject>
namespace Ui
{
    class HelloTriangleDockWidget : public Example_DockWidget
    {
    public:
        HelloTriangleDockWidget(QMainWindow *parent = nullptr) : Example_DockWidget(parent)
        {
            setupUi(parent);
        }
        QPushButton *pb_hello_triangle;
        QPushButton *pb_hello_triangle_index;
        QPushButton *pb_hello_triangle_exersice1;
        QPushButton *pb_hello_triangle_exersice2;
        QPushButton *pb_hello_triangle_exersice3;
        QToolBox *toolBox2 = nullptr;
        QWidget *tool_show2 = nullptr;
        void setupUi(QMainWindow *dockWidget);
        void New_dw_examples();
    };
}
class HelloTriangleDockWidget : public Example_DockWidget
{
    Q_OBJECT
public:
    HelloTriangleDockWidget(QMainWindow *parent = nullptr);
    ~HelloTriangleDockWidget();

private:
    void setupWidget(QMainWindow *widget);
    void setupWidgetLayoutAndStyle(QMainWindow *widget);
    void connectSignals(QMainWindow *widget);

public:
    Ui::HelloTriangleDockWidget *ui;

private:
};
