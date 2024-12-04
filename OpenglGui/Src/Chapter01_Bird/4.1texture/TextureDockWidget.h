#pragma once
#include <QDockWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QObject>
#include "glDockWidget.h"
#include "Textures.h"
#include "TextureWidget.h"
#include "TexturesExercise2.h"
#include "TexturesExercise3.h"
#include "TexturesExercise4.h"

class TextureDockWidget : public glDockWidget
{
    Q_OBJECT
public:
    TextureDockWidget(QWidget *parent = nullptr);
    ~TextureDockWidget();

private:
    void initDockWidget();
    void setupWidget(QWidget *widget);
    void setupWidgetLayoutAndStyle(QWidget *widget);
    void connectSignals(QWidget *widget);

public:
    Textures *pTextures = nullptr;
    TextureWidget *pTextureWidget = nullptr;
    TexturesExercise2 *pTexturesExercise2 = nullptr;
    TexturesExercise3 *pTexturesExercise3 = nullptr;
    TexturesExercise4 *pTexturesExercise4 = nullptr;

public slots:
    void pb_Textures_clicked();
    void pb_TextureWidget_clicked();
    void pb_Texture_exercise2_clicked();
    void pb_Texture_exercise3_clicked();
    void pb_Texture_exercise4_clicked();
};
