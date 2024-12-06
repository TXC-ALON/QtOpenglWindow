#pragma once
#include <QDockWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QObject>
#include "glDockWidget.h"
// 这里是变换加入的地方
#include "Review_glsl.h"

class ReviewDockWidget : public glDockWidget
{
    Q_OBJECT
public:
    ReviewDockWidget(QWidget *parent = nullptr);
    ~ReviewDockWidget();

private:
    void initDockWidget();
    void setupWidget(QWidget *widget);
    void setupWidgetLayoutAndStyle(QWidget *widget);
    void connectSignals(QWidget *widget);

public:
    Review_GLSL *pReview_GLSL = nullptr;
    void pb_Review_GLSL_clicked();
};
