#pragma once
#include <QObject>
#include <QWidget>
#include "glWidget.h"
class glDockWidget : public QWidget
{
    Q_OBJECT
public:
    glDockWidget(QWidget *parent = nullptr);
    ~glDockWidget();

public:
    virtual void refresh_tool_control(GLWidget *widget) = 0;
public slots:
};