#pragma once

#include <QObject>
#include <QPushButton>
#include <QVBoxLayout>

#include "glDockWidget.h"

class DebugOutput;
class TextRendering;

// 第七章：实战（调试输出、文本渲染）
class InPractice_DockWidget : public glDockWidget
{
    Q_OBJECT
public:
    InPractice_DockWidget(QWidget *parent = nullptr);
    ~InPractice_DockWidget();

private:
    void initDockWidget();
    void setupWidget(QWidget *widget);
    void setupWidgetLayoutAndStyle(QWidget *widget);
    void connectSignals(QWidget *widget);

public:
    DebugOutput *pDebugOutput = nullptr;
    TextRendering *pTextRendering = nullptr;

private slots:
    void pb_DebugOutput_clicked();
    void pb_TextRendering_clicked();
};
