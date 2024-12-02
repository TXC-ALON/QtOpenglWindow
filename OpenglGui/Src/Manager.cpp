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
    HelloTriangleDockWidget *DockWidget;
    addDockWidgetToLayout(DockWidget);
}
void Manager::hello_shader_dockwidget()
{
    ShadersDockWidget *DockWidget;
    addDockWidgetToLayout(DockWidget);
}
void Manager::texture_dockwidget()
{
    TextureDockWidget *DockWidget;
    addDockWidgetToLayout(DockWidget);
}
void Manager::transform_dockwidget()
{
    TransformationsDockWidget *DockWidget;
    addDockWidgetToLayout(DockWidget);
}
void Manager::corrdinate_dockwidget()
{
    CoordinateSystemsDockWidget *DockWidget;
    addDockWidgetToLayout(DockWidget);
}
void Manager::camera_dockwidget()
{
    CameraDockWidget *DockWidget;
    addDockWidgetToLayout(DockWidget);
}
//// OpenglWidget

void Manager::hello_triangle()
{
    qDebug() << "Manager -- hello_triangle";
    HelloTriangle *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}
void Manager::hello_triangle_index()
{
    qDebug() << "Manager -- hello_triangle_index";
    HelloTriangleIndexed *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}

void Manager::hello_triangle_exersice1()
{
    qDebug() << "Manager -- hello_triangle_exersice1";
    HelloTriangleExercise1 *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}
void Manager::hello_triangle_exersice2()
{
    qDebug() << "Manager -- hello_triangle_exersice2";
    HelloTriangleExercise2 *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}
void Manager::hello_triangle_exersice3()
{
    qDebug() << "Manager -- hello_triangle_exersice3";
    HelloTriangleExercise3 *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}

void Manager::shaders_interpolation()
{
    qDebug() << "Manager -- shaders_interpolation";
    ShadersInterpolation *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}

void Manager::texture()
{
    qDebug() << "Manager -- texture";
    Textures *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}
void Manager::texture_exercise1()
{
    qDebug() << "Manager -- textureWidget ";
    TextureWidget *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}
void Manager::texture_exercise2()
{
    qDebug() << "Manager -- texture_exercise2";
    TexturesExercise2 *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}

void Manager::texture_exercise3()
{
    qDebug() << "Manager -- texture_exercise3";
    TexturesExercise3 *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}
void Manager::texture_exercise4()
{
    qDebug() << "Manager -- texture_exercise4";
    TexturesExercise4 *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}

void Manager::transformations()
{
    qDebug() << "Manager -- transformations";
    Transformations *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}

void Manager::coordinatesystems()
{
    qDebug() << "Manager -- coordinatesystems";
    CoordinateSystems *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}

void Manager::coordinatesystems_depth()
{
    qDebug() << "Manager -- coordinatesystems_depth";
    CoordinateSystemsDepth *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}

void Manager::coordinatesystems_exercise()
{
    qDebug() << "Manager -- coordinatesystems_exercise";
    CoordinateSystemsExercise *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}

void Manager::camera_circle()
{
    qDebug() << "Manager -- camera_circle";
    CameraCircle *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}

void Manager::camera_interact()
{
    qDebug() << "Manager -- camera_interact";
    CameraInteract *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}

void Manager::camera_class()
{
    qDebug() << "Manager -- camera_class";
    CameraClass *openGLWidget;
    addOpenGLWidgetToLayout(openGLWidget);
}

void Manager::updateDepthTest(bool checked)
{
}
