#pragma once
#include <QDockWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QObject>
#include <ui_texture.h>
#include "Textures.h"
#include "TextureWidget.h"
#include "TexturesExercise2.h"
#include "TexturesExercise3.h"
#include "TexturesExercise4.h"

namespace Ui
{
    class texture;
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
    Textures* pTextures = nullptr;
    TextureWidget* pTextureWidget = nullptr;
    TexturesExercise2* pTexturesExercise2 = nullptr;
    TexturesExercise3* pTexturesExercise3 = nullptr;
    TexturesExercise4* pTexturesExercise4 = nullptr;


public:
    Ui::texture *ui;
};
