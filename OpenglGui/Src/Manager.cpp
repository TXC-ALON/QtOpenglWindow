#include "Manager.h"
#include "mainwindow.h"
void Manager::ClearDockWidget()
{
    if (mainWindow->ui->dw_example)
    {
        std::cout << "ui->dw_example" << std::endl;
        mainWindow->removeDockWidget(mainWindow->ui->dw_example);
        delete mainWindow->ui->dw_example;
        mainWindow->ui->dw_example = nullptr;
    }
}
void Manager::UpdateDockWidget()
{
    mainWindow->update();
}
void Manager::setGLwidget(GLWidget *widget)
{
    if (widget == nullptr)
    {
        std::cout << "widget == nullptr" << std::endl;
        return;
    }
    std::cout << "setGLwidget" << std::endl;

    if (mainWindow->ui->openGLWidget != nullptr)
    {
        mainWindow->ui->gridLayout_3->removeWidget(mainWindow->ui->openGLWidget);
        delete mainWindow->ui->openGLWidget;
        mainWindow->ui->openGLWidget = nullptr;
    }
    widget->setMinimumSize(QSize(800, 600));
    mainWindow->ui->openGLWidget = widget;
    mainWindow->ui->gridLayout_3->addWidget(mainWindow->ui->openGLWidget, 2, 0, 1, 1);
}
void Manager::ClearGL()
{
    if (mainWindow->ui->openGLWidget)
    {
        mainWindow->ui->gridLayout_3->removeWidget(mainWindow->ui->openGLWidget);
        delete mainWindow->ui->openGLWidget;
        mainWindow->ui->openGLWidget = nullptr;
    }
}
void Manager::UpdateGL()
{
    mainWindow->update();
}

////Dockwidget
void Manager::hello_triangle_dockwidget()
{
    addDockWidgetToLayout(pHelloTriangleDockWidget);
}
void Manager::hello_shader_dockwidget()
{
    addDockWidgetToLayout(pShadersDockWidget);
}
void Manager::texture_dockwidget()
{
    addDockWidgetToLayout(pTextureDockWidget);
}
void Manager::transform_dockwidget()
{
    addDockWidgetToLayout(pTransformationsDockWidget);
}
void Manager::corrdinate_dockwidget()
{
    qDebug() << "corrdinate_dockwidget";
    addDockWidgetToLayout(pCoordinateSystemsDockWidget);
}
void Manager::camera_dockwidget()
{
    addDockWidgetToLayout(pCameraDockWidget);
}
//// OpenglWidget

void Manager::hello_triangle()
{
    qDebug() << "Manager -- hello_triangle";
    addOpenGLWidgetToLayout(pHelloTriangleDockWidget->pHelloTriangle);
}
void Manager::hello_triangle_index()
{
    qDebug() << "Manager -- hello_triangle_index";
    addOpenGLWidgetToLayout(pHelloTriangleDockWidget->pHelloTriangleIndexed);
}

void Manager::hello_triangle_exersice1()
{
    qDebug() << "Manager -- hello_triangle_exersice1";
    addOpenGLWidgetToLayout(pHelloTriangleDockWidget->pHelloTriangleExercise1);
}
void Manager::hello_triangle_exersice2()
{
    qDebug() << "Manager -- hello_triangle_exersice2";
    addOpenGLWidgetToLayout(pHelloTriangleDockWidget->pHelloTriangleExercise2);
}
void Manager::hello_triangle_exersice3()
{
    qDebug() << "Manager -- hello_triangle_exersice3";
    addOpenGLWidgetToLayout(pHelloTriangleDockWidget->pHelloTriangleExercise3);
}

void Manager::shaders_interpolation()
{
    qDebug() << "Manager -- shaders_interpolation";
    addOpenGLWidgetToLayout(pShadersDockWidget->pShadersInterpolation);
}

void Manager::texture()
{
    qDebug() << "Manager -- texture";
    addOpenGLWidgetToLayout(pTextureDockWidget->pTextures);
}
void Manager::texture_exercise1()
{
    qDebug() << "Manager -- textureWidget ";
    addOpenGLWidgetToLayout(pTextureDockWidget->pTextureWidget);
}
void Manager::texture_exercise2()
{
    qDebug() << "Manager -- texture_exercise2";

    addOpenGLWidgetToLayout(pTextureDockWidget->pTexturesExercise2);
}

void Manager::texture_exercise3()
{
    qDebug() << "Manager -- texture_exercise3";
    addOpenGLWidgetToLayout(pTextureDockWidget->pTexturesExercise3);
}
void Manager::texture_exercise4()
{
    qDebug() << "Manager -- texture_exercise4";
    addOpenGLWidgetToLayout(pTextureDockWidget->pTexturesExercise4);
}

void Manager::transformations()
{
    qDebug() << "Manager -- transformations";
    addOpenGLWidgetToLayout(pTransformationsDockWidget->pTransformations);
}

void Manager::coordinatesystems()
{
    qDebug() << "Manager -- coordinatesystems";
    addOpenGLWidgetToLayout(pCoordinateSystemsDockWidget->pCoordinateSystems);
}

void Manager::coordinatesystems_depth()
{
    qDebug() << "Manager -- coordinatesystems_depth";
    addOpenGLWidgetToLayout(pCoordinateSystemsDockWidget->pCoordinateSystemsDepth);
}

void Manager::coordinatesystems_exercise()
{
    qDebug() << "Manager -- coordinatesystems_exercise";
    addOpenGLWidgetToLayout(pCoordinateSystemsDockWidget->pCoordinateSystemsExercise);
}

void Manager::camera_circle()
{
    qDebug() << "Manager -- camera_circle";
    addOpenGLWidgetToLayout(pCameraDockWidget->pCameraCircle);
}

void Manager::camera_interact()
{
    qDebug() << "Manager -- camera_interact";
    addOpenGLWidgetToLayout(pCameraDockWidget->pCameraInteract);
}

void Manager::camera_class()
{
    qDebug() << "Manager -- camera_class";
    addOpenGLWidgetToLayout(pCameraDockWidget->pCameraClass);
}

void Manager::updateDepthTest(bool checked)
{
}
