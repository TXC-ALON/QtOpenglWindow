#include "Manager.h"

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
void Manager::hellotriangle()
{
    ClearGL();
    qDebug() << "Manager -- hellotriangle";
    HelloTriangle *openGLWidget = new HelloTriangle(mainWindow);
    openGLWidget->setMinimumSize(QSize(800, 600));
    mainWindow->ui->gridLayout_3->addWidget(openGLWidget, 2, 0, 1, 1); // 假设你有一个布局layout
    UpdateGL();
}