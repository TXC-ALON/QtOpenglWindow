#ifndef GLWIDGET_H
#define GLWIDGET_H

#include <QOpenGLWidget>
#include <QCheckBox>
#include <QOpenGLFunctions_3_3_Core>
#include <QPushButton>
#include <QVBoxLayout>
#include <QSlider>
#include <QLabel>
#include <QDebug>
#include <QTimer>
enum DrawMode
{
    PointMode,
    WireframeMode,
    FillMode
};
class GLWidget : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core
{
    Q_OBJECT

public:
    explicit GLWidget(QWidget *parent = nullptr);
    virtual ~GLWidget();

public:
    virtual QWidget *createControlPanel() { return nullptr; };
    void applyDrawMode();
    void createDrawModeControl();
private slots:
    void setDrawMode(DrawMode mode);

protected:
    virtual void initializeGL() {};
    virtual void resizeGL(int w, int h) {};
    virtual void paintGL() {};
    virtual void init_paintGL();
    virtual void end_paintGL();

private:
    DrawMode currentDrawMode;
};

#endif // GLWIDGET_H