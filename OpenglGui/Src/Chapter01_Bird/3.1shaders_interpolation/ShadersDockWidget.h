#pragma once
#include <QDockWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QObject>
#include <ui_shaders_interpolation.h>

#include "ShadersInterpolation.h"
namespace Ui
{
    class helloshaders;
}
class ShadersDockWidget : public QWidget
{
    Q_OBJECT
public:
    ShadersDockWidget(QWidget *parent = nullptr);
    ~ShadersDockWidget();

private:
    void setupWidget(QWidget *widget);
    void setupWidgetLayoutAndStyle(QWidget *widget);
    void connectSignals(QWidget *widget);
public:
    ShadersInterpolation* pShadersInterpolation = nullptr;
public:
    Ui::helloshaders *ui;
};
