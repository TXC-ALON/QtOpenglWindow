
#pragma once

#include <QDockWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QObject>
#include "glDockWidget.h"

class Depth_testng;
class Stencil_testing;
class Blending;
class Face_culling;
class Frame_buffers;
class Cubemaps;
class Advanced_Data;
class Advanced_GLSL;
class Geometry_Shader;
class Instancing;
class Anti_Aliasing;

class AdvancedOpenGL_DockWidget : public glDockWidget
{
    Q_OBJECT
public:
    AdvancedOpenGL_DockWidget(QWidget *parent = nullptr);
    ~AdvancedOpenGL_DockWidget();

private:
    void initDockWidget();
    void setupWidget(QWidget *widget);
    void setupWidgetLayoutAndStyle(QWidget *widget);
    void connectSignals(QWidget *widget);

public:
    Depth_testng *pDepth_testng = nullptr;
    Stencil_testing *pStencil_testing = nullptr;
    Blending *pBlending = nullptr;
    Face_culling *pFace_culling = nullptr;
    Frame_buffers *pFrame_buffers = nullptr;
    Cubemaps *pCubemaps = nullptr;
    Advanced_Data *pAdvanced_Data = nullptr;
    Advanced_GLSL *pAdvanced_GLSL = nullptr;
    Geometry_Shader *pGeometry_Shader = nullptr;
    Instancing *pInstancing = nullptr;
    Anti_Aliasing *pAnti_Aliasing = nullptr;
private slots:
    void pb_Depth_testng_clicked();
    void pb_Stencil_testing_clicked();
    void pb_Blending_clicked();
    void pb_Face_culling_clicked();
    void pb_Frame_buffers_clicked();
    void pb_Cubemaps_clicked();
    void pb_Advanced_Data_clicked();
    void pb_Advanced_GLSL_clicked();
    void pb_Geometry_Shader_clicked();
    void pb_Instancing_clicked();
    void pb_Anti_Aliasing_clicked();
};


