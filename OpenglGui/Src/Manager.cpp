#include "Manager.h"
#include "mainwindow.h"
void Manager::ClearDockWidget()
{
    if (mainWindow->ui->dw_example)
    {
        // std::cout << "ui->dw_example" << std::endl;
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
    // std::cout << "setGLwidget" << std::endl;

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
    addDockWidgetToLayout(pCoordinateSystemsDockWidget);
}
void Manager::camera_dockwidget()
{
    addDockWidgetToLayout(pCameraDockWidget);
}
void Manager::review_dockwidget()
{
    addDockWidgetToLayout(pReviewDockWidget);
}

void Manager::basic_lighting_dockwidget()
{
    addDockWidgetToLayout(pBasicLighting_DockWidget);
}

void Manager::materials_dockwidget()
{
    addDockWidgetToLayout(pMaterials_DockWidget);
}

void Manager::lighting_maps_dockwidget()
{
    addDockWidgetToLayout(pLightingMaps_DockWidget);
}

void Manager::light_casters_dockwidget()
{
    addDockWidgetToLayout(pLightCasters_DockWidget);
}

void Manager::multiple_lights_dockwidget()
{
    addDockWidgetToLayout(pMultiLights_DockWidget);
}

void Manager::review_lights_dockwidget()
{
    addDockWidgetToLayout(pReviewLighting_DockWidget);
}

void Manager::load_model_dockwidget()
{
    addDockWidgetToLayout(pLoadModel_DockWidget);
}

// --OpenglWidget
