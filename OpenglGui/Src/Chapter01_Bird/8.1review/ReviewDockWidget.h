#pragma once
#include <QDockWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QObject>
#include "glDockWidget.h"
// 这里是变换加入的地方
// #include "Transformations.h"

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
    // Transformations *pTransformations = nullptr;
    // void pb_Transformations_clicked();
};
