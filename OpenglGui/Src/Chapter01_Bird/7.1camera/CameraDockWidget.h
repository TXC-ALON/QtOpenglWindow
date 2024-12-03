#pragma once
#include <QDockWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QObject>
#include <ui_CameraDockWidget.h>
#include "CameraCircle.h"
#include "CameraInteract.h"
#include "CameraClass.h"

namespace Ui
{
    class CameraDockWidget;
}
class CameraDockWidget : public QWidget
{
    Q_OBJECT
public:
    CameraDockWidget(QWidget *parent = nullptr);
    ~CameraDockWidget();

private:
    void setupWidget(QWidget *widget);
    void setupWidgetLayoutAndStyle(QWidget *widget);
    void connectSignals(QWidget *widget);

public:
    CameraCircle *pCameraCircle = nullptr;
    CameraInteract *pCameraInteract = nullptr;
    CameraClass *pCameraClass = nullptr;

public:
    Ui::CameraDockWidget *ui;
};
