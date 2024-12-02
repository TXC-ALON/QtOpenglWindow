#pragma once

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QToolButton>
#include <QMessageBox>
#include <QDir>
#include <QSettings>
#include <iostream>
#include "Chapter_headers.h"

#include <QObject>
#include <QMutex>
#include <QMutexLocker>
#include <QDebug>

class MainWindow;
class Manager : public QObject
{
    Q_OBJECT

private:
    // 私有构造函数
    Manager(QObject *parent = nullptr) : QObject(parent)
    {
        // 初始化代码
    }

    // 删除拷贝构造函数和赋值操作符
    Manager(const Manager &) = delete;
    Manager &operator=(const Manager &) = delete;
    // 存储QMainWindow的指针

public:
    MainWindow *mainWindow;
    // 静态方法来获取单例实例
    static Manager *get_instance()
    {
        static QMutex mutex;                  // 用于线程安全
        static Manager *m_instance = nullptr; // 单例实例

        QMutexLocker locker(&mutex); // 自动锁定和解锁
        if (m_instance == nullptr)
        {
            m_instance = new Manager();
        }
        return m_instance;
    }
    void setMainWindow(MainWindow *window)
    {
        mainWindow = window;
    }
    void ClearGL();
    void UpdateGL();
    void ClearDockWidget();
    void UpdateDockWidget();
    template <typename T>
    void addOpenGLWidgetToLayout(T *&widget)
    {
        ClearGL();
        widget = new T(mainWindow);
        widget->setMinimumSize(QSize(800, 600));
        mainWindow->ui->openGLWidget = widget;
        mainWindow->ui->gridLayout_3->addWidget(mainWindow->ui->openGLWidget, 2, 0, 1, 1);
        UpdateGL();
    }
    void PrintCurrentOpenGLWidgetType(QOpenGLWidget *widget)
    {
        if (widget)
        {
            // 使用typeid获取widget的类型信息
            const std::type_info &typeInfo = typeid(*widget);
            // 获取类型名称
            const char *typeName = typeInfo.name();
            // 打印类型名称
            std::cout << "Current OpenGL widget type: " << typeName << std::endl;
        }
        else
        {
            std::cout << "Widget pointer is null." << std::endl;
        }
    }
    template <typename T>
    T *GetCurrentOpenGLWidget()
    {
        QOpenGLWidget *widget = mainWindow->ui->openGLWidget;
        if (widget)
        {
            PrintCurrentOpenGLWidgetType(widget);
            // 使用dynamic_cast尝试将基类指针转换为子类指针
            return dynamic_cast<T *>(widget);
        }
        return nullptr;
    }
    template <typename T>
    void addDockWidgetToLayout(T *&widget)
    {
        ClearDockWidget();
        widget = new T(mainWindow);
        mainWindow->ui->dw_example = widget->ui->dw_example;
        widget->ui->dw_example = nullptr;
        mainWindow->ui->dw_example->setObjectName("dw_example");
        widget->setMinimumSize(QSize(200, 170));
        mainWindow->addDockWidget(Qt::DockWidgetArea::RightDockWidgetArea, mainWindow->ui->dw_example);
        UpdateDockWidget();
    }

public:
    HelloTriangleDockWidget *HelloTriangleDockWidget;
    ShadersDockWidget *ShadersDockWidget;
    TextureDockWidget *TextureDockWidget;
    TransformationsDockWidget *TransformationsDockWidget;
    CoordinateSystemsDockWidget *CoordinateSystemsDockWidget;
    CameraDockWidget *CameraDockWidget;

public slots:
    // 定义槽函数来处理接收到的信号
    // dockwidget
    void hello_triangle_dockwidget();
    void hello_shader_dockwidget();
    void texture_dockwidget();
    void transform_dockwidget();
    void corrdinate_dockwidget();
    void camera_dockwidget();

public slots:
    // opengl
    void hello_triangle();
    void hello_triangle_index();
    void hello_triangle_exersice1();
    void hello_triangle_exersice2();
    void hello_triangle_exersice3();
    void shaders_interpolation();
    void texture();
    void texture_exercise1();
    void texture_exercise2();
    void texture_exercise3();
    void texture_exercise4();
    void transformations();
    void coordinatesystems();
    void coordinatesystems_depth();
    void coordinatesystems_exercise();
    void camera_circle();
    void camera_interact();
    void camera_class();

public:
    void updateDepthTest(bool checked);
signals:
    // 如果需要，可以定义自己的信号
    void dataProcessed(const QString &processedData);
};
