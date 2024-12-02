#ifndef GLWIDGET_H
#define GLWIDGET_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QCheckBox>

class GLWidget : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT

public:
    explicit GLWidget(QWidget *parent = nullptr);
    ~GLWidget();

public slots:
    void setDepthTesting(bool enable);
    void setWireframeMode(bool enable);

protected:
    virtual void initializeGL() = 0;
    virtual void resizeGL(int w, int h) = 0;
    virtual void paintGL() = 0;

private:
    bool depthTestingEnabled;
    bool wireframeModeEnabled;
};

#endif // GLWIDGET_H