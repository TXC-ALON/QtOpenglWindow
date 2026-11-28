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
void Manager::setGLwidget(GLWidget *newWidget)
{
    if (newWidget == nullptr)
    {
        std::cout << "newWidget == nullptr" << std::endl;
        return;
    }

    GLWidget *oldWidget = mainWindow->ui->openGLWidget;
    if (oldWidget == newWidget)
    {
        return;
    }

    // 旧控件的回收统一在这里做：
    // 先摘出布局并隐藏（避免和新控件挤在同一个格子里、也避免它继续出帧），
    // 再用 deleteLater 交给事件循环销毁 —— 此时新控件的上下文已经 current，
    // 就地 delete 会把仍在绘制/正在切换上下文的 QOpenGLWidget 直接析构掉，
    // 正是以前那条 "todo 设置这个不知为何会崩溃" 的来源。
    if (oldWidget != nullptr)
    {
        mainWindow->ui->gridLayout_main->removeWidget(oldWidget);
        oldWidget->hide();
        oldWidget->deleteLater();
        mainWindow->ui->openGLWidget = nullptr;
    }

    newWidget->setMinimumSize(QSize(800, 600));
    mainWindow->ui->openGLWidget = newWidget;
    mainWindow->ui->gridLayout_main->addWidget(mainWindow->ui->openGLWidget, 1, 1, 1, 1);

    // mainWindow->ui->gridLayout_main->removeWidget(mainWindow->ui->openGLWidget);
    // delete mainWindow->ui->openGLWidget;
    // mainWindow->ui->openGLWidget = nullptr;
    // newWidget->setMinimumSize(QSize(800, 600));
    // mainWindow->ui->openGLWidget = newWidget;
    // mainWindow->ui->gridLayout_main->addWidget(mainWindow->ui->openGLWidget, 1, 1, 1, 1);
}

void Manager::setupSurfaceFormat(int samples)
{
    QSurfaceFormat format;
    format.setSamples(samples);                     // 设置多采样级别
    format.setDepthBufferSize(24);                  // 设置深度缓冲区大小
    format.setStencilBufferSize(8);                 // 设置模板缓冲区大小
    format.setVersion(3, 3);                        // 设置OpenGL版本
    format.setProfile(QSurfaceFormat::CoreProfile); // 设置OpenGL核心模式
    QSurfaceFormat::setDefaultFormat(format);
}
void Manager::UpdateCameraDockWidget(QWidget *camera_widget)
{
    // qDebug() << "start UpdateCameraDockWidget";
    //  qDebug() << "dw_camera address:" << static_cast<void *>(mainWindow->ui->dw_camera);
    //  qDebug() << "camera_widget address:" << static_cast<void *>(mainWindow->ui->camera_widget);
    if (mainWindow->ui->dw_camera && mainWindow->ui->camera_widget)
    {
        mainWindow->ui->gridLayout_9->removeWidget(mainWindow->ui->camera_widget);
        delete mainWindow->ui->camera_widget;
        mainWindow->ui->camera_widget = nullptr;
        mainWindow->ui->camera_widget = camera_widget;
        mainWindow->ui->gridLayout_9->addWidget(mainWindow->ui->camera_widget);
    }
    else
    {
        qDebug() << "UpdateCameraDockWidget failed";
    }
}
void Manager::ClearGL()
{
    qDebug() << "Manager::ClearGL() start";

    if (mainWindow->ui->openGLWidget)
    {
        mainWindow->ui->gridLayout_main->removeWidget(mainWindow->ui->openGLWidget);
        delete mainWindow->ui->openGLWidget;
        mainWindow->ui->openGLWidget = nullptr;
    }
    if (mainWindow->ui->dw_camera && mainWindow->ui->camera_widget)
    {
        mainWindow->ui->gridLayout_9->removeWidget(mainWindow->ui->camera_widget);
        delete mainWindow->ui->camera_widget;
        mainWindow->ui->camera_widget = nullptr;
        mainWindow->ui->camera_widget = new QWidget(mainWindow->ui->dw_camera);
        mainWindow->ui->gridLayout_9->addWidget(mainWindow->ui->camera_widget);
    }
    qDebug() << "Manager::ClearGL() end";
}
void Manager::UpdateGL()
{
    qDebug() << "Manager::UpdateGL() start";
    mainWindow->update();
    qDebug() << "Manager::UpdateGL() end";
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

void Manager::load_advancedOpenGL_dockwidget()
{
    qDebug() << "load_advancedOpenGL_dockwidget";
    addDockWidgetToLayout(pAdvancedOpenGL_DockWidget);
}

void Manager::load_advancedLighting_dockwidget()
{
    qDebug() << "load_advancedLighting_dockwidget";
    addDockWidgetToLayout(pAdvancedLighting_DockWidget);
}

void Manager::load_pbr_dockwidget()
{
    qDebug() << "load_pbr_dockwidget";
    addDockWidgetToLayout(pPBR_DockWidget);
}

void Manager::load_inPractice_dockwidget()
{
    qDebug() << "load_inPractice_dockwidget";
    addDockWidgetToLayout(pInPractice_DockWidget);
}

// --OpenglWidget
