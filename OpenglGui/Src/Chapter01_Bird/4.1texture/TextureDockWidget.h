#pragma once
#include <QDockWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <Manager.h>
#include <QObject>
#include <ui_texture.h>


namespace Ui
{
    class  texture;
}
class TextureDockWidget : public QWidget
{
    Q_OBJECT
public:
    TextureDockWidget(QWidget *parent = nullptr);
    ~TextureDockWidget();

private:
    void setupWidget(QWidget *widget);
    void setupWidgetLayoutAndStyle(QWidget *widget);
    void connectSignals(QWidget *widget);

public:
    Ui::texture *ui;
};
