#pragma once
#include <QtCore/QVariant>
#include <QtOpenGLWidgets/QOpenGLWidget>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDockWidget>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QToolBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

namespace Ui
{
    class Example_DockWidget
    {
    public:
        Example_DockWidget(QMainWindow *parent = nullptr)
        {
            setupUi(parent);
        }
        QDockWidget *dw_example = nullptr;
        QWidget *dockWidgetContents = nullptr;
        QGridLayout *gridLayout_4 = nullptr;
        QStackedWidget *stackedWidget = nullptr;
        QWidget *detail_page = nullptr;
        QWidget *example_page = nullptr;
        QHBoxLayout *horizontalLayout = nullptr;
        QToolBox *toolBox = nullptr;
        QWidget *tool_show = nullptr;
        QSpacerItem *verticalSpacer;
        QVBoxLayout *verticalLayout_1 = nullptr;
        QPushButton *pushButton_6 = nullptr;
        QWidget *tool_tips = nullptr;
        QVBoxLayout *verticalLayout_2 = nullptr;
        QPushButton *pushButton_7 = nullptr;
        void setupUi(QMainWindow *dockWidget);
    };
}

class Example_DockWidget : public QDockWidget
{
    Q_OBJECT

public:
    explicit Example_DockWidget(QMainWindow *parent = nullptr);
    ~Example_DockWidget();

private:
    void setupWidget(QMainWindow *widget);
    void setupWidgetLayoutAndStyle(QMainWindow *widget);
    void connectSignals(QMainWindow *widget);

public:
    Ui::Example_DockWidget *ui;
};
