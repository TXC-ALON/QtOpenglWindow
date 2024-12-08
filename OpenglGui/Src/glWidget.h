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
#include <QTime>
#include <QTimer>
#include <QElapsedTimer>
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
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    virtual void custom_initializeGL();
    virtual void custom_resizeGL(int w, int h);
    virtual void custom_paintGL();
    void init_paintGL();
    void end_paintGL();

private:
    DrawMode currentDrawMode;
};

#endif // GLWIDGET_H