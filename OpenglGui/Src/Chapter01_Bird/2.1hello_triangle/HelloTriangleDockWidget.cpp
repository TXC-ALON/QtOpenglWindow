#include "HelloTriangleDockWidget.h"
#include <QToolBox>
#include <iostream>
#include <QLabel>
namespace Ui
{
    void HelloTriangleDockWidget::setupUi(QMainWindow *dockWidget)
    {
        New_dw_examples();
    }
    void HelloTriangleDockWidget::New_dw_examples()
    {
        gridLayout_4->removeWidget(stackedWidget);
        delete stackedWidget;
        stackedWidget = nullptr;
        example_page = nullptr;
        detail_page = nullptr;
        toolBox = nullptr;
        tool_show = nullptr;
        tool_tips = nullptr;
        example_page = new QWidget();
        example_page->setObjectName("example_page");
        horizontalLayout = new QHBoxLayout(example_page);
        horizontalLayout->setObjectName("horizontalLayout");
        stackedWidget = new QStackedWidget(dockWidgetContents);
        stackedWidget->setObjectName("stackedWidget");
        toolBox = new QToolBox(example_page);
        toolBox->setObjectName("toolBox");
        //**tool_show
        tool_show = new QWidget();
        tool_show->setObjectName("tool_show");
        tool_show->setGeometry(QRect(0, 0, 164, 702));
        verticalLayout_1 = new QVBoxLayout(tool_show);
        verticalLayout_1->setObjectName("verticalLayout_1");

        // 从这里开始插入tool_show的按钮
        pb_hello_triangle = new QPushButton(tool_show);
        pb_hello_triangle->setObjectName("hello_triangle");
        pb_hello_triangle->setText(QCoreApplication::translate("MainWindow", "hello_triangle", nullptr));
        verticalLayout_1->addWidget(pb_hello_triangle);

        pb_hello_triangle_index = new QPushButton(tool_show);
        pb_hello_triangle_index->setObjectName("pb_hello_triangle_index");
        pb_hello_triangle_index->setText(QCoreApplication::translate("MainWindow", "hello_triangle_index", nullptr));
        verticalLayout_1->addWidget(pb_hello_triangle_index);

        pb_hello_triangle_exersice1 = new QPushButton(tool_show);
        pb_hello_triangle_exersice1->setObjectName("pb_hello_triangle_exersice1");
        pb_hello_triangle_exersice1->setText(QCoreApplication::translate("MainWindow", "hello_triangle_exersice1", nullptr));
        verticalLayout_1->addWidget(pb_hello_triangle_exersice1);

        pb_hello_triangle_exersice2 = new QPushButton(tool_show);
        pb_hello_triangle_exersice2->setObjectName("pb_hello_triangle_exersice2");
        pb_hello_triangle_exersice2->setText(QCoreApplication::translate("MainWindow", "hello_triangle_exersice2", nullptr));
        verticalLayout_1->addWidget(pb_hello_triangle_exersice2);

        pb_hello_triangle_exersice3 = new QPushButton(tool_show);
        pb_hello_triangle_exersice3->setObjectName("pb_hello_triangle_exersice3");
        pb_hello_triangle_exersice3->setText(QCoreApplication::translate("MainWindow", "hello_triangle_exersice3", nullptr));
        verticalLayout_1->addWidget(pb_hello_triangle_exersice3);

        // 垂直间隔符
        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
        verticalLayout_1->addItem(verticalSpacer);
        toolBox->addItem(tool_show, QString::fromUtf8("\347\244\272\344\276\213\345\217\202\346\225\260"));

        // **tooltips
        tool_tips = new QWidget();
        tool_tips->setObjectName("tool_tips");
        tool_tips->setGeometry(QRect(0, 0, 164, 702));
        verticalLayout_2 = new QVBoxLayout(tool_tips);
        verticalLayout_2->setObjectName("verticalLayout_2");
        // 这里插入tooltips
        pushButton_7 = new QPushButton(tool_tips);
        pushButton_7->setObjectName("pushButton_7");
        pushButton_7->setText(QCoreApplication::translate("MainWindow", "PushButton", nullptr));
        verticalLayout_2->addWidget(pushButton_7);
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
    }

}
HelloTriangleDockWidget::HelloTriangleDockWidget(QMainWindow *parent) : Example_DockWidget(parent)
{
    ui = new Ui::HelloTriangleDockWidget(parent);
    ui->New_dw_examples();
    setupWidget(parent);
}

HelloTriangleDockWidget::~HelloTriangleDockWidget()
{
}
void HelloTriangleDockWidget::setupWidget(QMainWindow *widget)
{
    // addToolBoxWithButtons();
    setupWidgetLayoutAndStyle(widget);
    connectSignals(widget);
}
void HelloTriangleDockWidget::setupWidgetLayoutAndStyle(QMainWindow *widget)
{
}
void HelloTriangleDockWidget::connectSignals(QMainWindow *widget)
{
    QObject::connect(ui->pb_hello_triangle, &QPushButton::clicked, Manager::get_instance(), &Manager::hellotriangle);
    // connect(ui->pb_hello_triangle_index, &QPushButton::clicked, this, &Manager::hello_triangle_index);
    // connect(ui->pb_hello_triangle_exersice1, &QPushButton::clicked, this, &Manager::hello_triangle_exersice1);
    // connect(ui->pb_hello_triangle_exersice2, &QPushButton::clicked, this, &Manager::hello_triangle_exersice2);
    // connect(ui->pb_hello_triangle_exersice3, &QPushButton::clicked, this, &Manager::hello_triangle_exersice3);
}
