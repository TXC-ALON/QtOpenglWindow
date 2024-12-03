#ifndef GLWIDGET_H
#define GLWIDGET_H

#include <QOpenGLWidget>
#include <QCheckBox>
#include <QOpenGLFunctions_3_3_Core>
class GLWidget : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core
{
    Q_OBJECT

public:
    explicit GLWidget(QWidget *parent = nullptr);
    virtual ~GLWidget();

public slots:
    void setDepthTesting(bool enable);
    void setWireframeMode(bool enable);

protected:
    virtual void initializeGL(){};
    virtual void resizeGL(int w, int h) {};
    virtual void paintGL() {};

private:
    bool depthTestingEnabled;
    bool wireframeModeEnabled;
};

#endif // GLWIDGET_H