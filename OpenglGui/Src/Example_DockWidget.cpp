#include "Example_DockWidget.h"
#include <iostream>
namespace Ui
{
    void Example_DockWidget::setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow == nullptr)
        {
            std::cout << "Example_DockWidget MainWindow is nullptr" << std::endl;
            return;
        }
        dw_example = new QDockWidget(MainWindow);

        dw_example->setObjectName("dw_example");
        dw_example->setMinimumSize(QSize(200, 170));
        dockWidgetContents = new QWidget();
        dockWidgetContents->setObjectName("dockWidgetContents_2");
        gridLayout_4 = new QGridLayout(dockWidgetContents);
        gridLayout_4->setObjectName("gridLayout_4");
        stackedWidget = new QStackedWidget(dockWidgetContents);
        stackedWidget->setObjectName("stackedWidget");

        example_page = new QWidget();
        example_page->setObjectName("example_page");
        horizontalLayout = new QHBoxLayout(example_page);
        horizontalLayout->setObjectName("horizontalLayout");

        toolBox = new QToolBox(example_page);
        toolBox->setObjectName("toolBox");
        // tool_show
        tool_show = new QWidget();
        tool_show->setObjectName("tool_show");
        tool_show->setGeometry(QRect(0, 0, 164, 702));
        verticalLayout_1 = new QVBoxLayout(tool_show);
        verticalLayout_1->setObjectName("verticalLayout_1");
        toolBox->addItem(tool_show, QString::fromUtf8("\347\244\272\344\276\213\345\217\202\346\225\260"));

        // tooltips
        tool_tips = new QWidget();
        tool_tips->setObjectName("tool_tips");
        tool_tips->setGeometry(QRect(0, 0, 164, 702));
        verticalLayout_2 = new QVBoxLayout(tool_tips);
        verticalLayout_2->setObjectName("verticalLayout_2");

        toolBox->addItem(tool_tips, QString::fromUtf8("\347\244\272\344\276\213\345\244\207\346\263\250"));

        horizontalLayout->addWidget(toolBox);
        toolBox->setItemText(toolBox->indexOf(tool_show), QCoreApplication::translate("MainWindow", "\347\244\272\344\276\213\345\217\202\346\225\260", nullptr));
        toolBox->setItemText(toolBox->indexOf(tool_tips), QCoreApplication::translate("MainWindow", "\347\244\272\344\276\213\345\244\207\346\263\250", nullptr));

        stackedWidget->addWidget(example_page);
        detail_page = new QWidget();
        detail_page->setObjectName("detail_page");
        stackedWidget->addWidget(detail_page);

        gridLayout_4->addWidget(stackedWidget, 0, 0, 1, 1);
        dw_example->setWidget(dockWidgetContents);
        // MainWindow->addDockWidget(Qt::DockWidgetArea::RightDockWidgetArea, dw_example);
    }
}

Example_DockWidget::Example_DockWidget(QMainWindow *parent)
    : QDockWidget(parent) // 调用基类QDockWidget的构造函数
{
    ui = new Ui::Example_DockWidget();
    // ui->setupUi(parent); // 设置UI
    //     这里可以添加其他初始化代码
}
Example_DockWidget::~Example_DockWidget()
{
}
void Example_DockWidget::setupWidget(QMainWindow *widget)
{
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}
void Example_DockWidget::setupWidgetLayoutAndStyle(QMainWindow *widget)
{
}
void Example_DockWidget::connectSignals(QMainWindow *widget)
{
}