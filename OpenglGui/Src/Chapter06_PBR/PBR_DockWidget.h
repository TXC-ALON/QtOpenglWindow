#pragma once

#include <QObject>
#include <QPushButton>
#include <QVBoxLayout>

#include "glDockWidget.h"

class PBR_Lighting;
class PBR_IBL_Diffuse;
class PBR_IBL_Specular;

// 第六章：基于物理的渲染
class PBR_DockWidget : public glDockWidget
{
    Q_OBJECT
public:
    PBR_DockWidget(QWidget *parent = nullptr);
    ~PBR_DockWidget();

private:
    void initDockWidget();
    void setupWidget(QWidget *widget);
    void setupWidgetLayoutAndStyle(QWidget *widget);
    void connectSignals(QWidget *widget);

public:
    PBR_Lighting *pPBR_Lighting = nullptr;
    PBR_IBL_Diffuse *pPBR_IBL_Diffuse = nullptr;
    PBR_IBL_Specular *pPBR_IBL_Specular = nullptr;

private slots:
    void pb_PBR_Lighting_clicked();
    void pb_PBR_IBL_Diffuse_clicked();
    void pb_PBR_IBL_Specular_clicked();
};
