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
class GLWidget : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core
{
    Q_OBJECT

public:
    explicit GLWidget(QWidget *parent = nullptr);
    virtual ~GLWidget();

public:
    virtual QWidget *createControlPanel() { return tool_control; };
public slots:
    void setDepthTesting(bool enable);
    void setWireframeMode(bool enable);

protected:
    virtual void initializeGL() {};
    virtual void resizeGL(int w, int h) {};
    virtual void paintGL() {};

private:
    bool depthTestingEnabled;
    bool wireframeModeEnabled;
    QWidget *tool_control = nullptr;
};

#endif // GLWIDGET_H