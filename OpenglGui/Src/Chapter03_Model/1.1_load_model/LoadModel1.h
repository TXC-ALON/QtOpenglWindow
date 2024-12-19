#pragma once
#include <QOpenGLWidget>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>
#include "glWidget.h"
class LoadModel1 : public GLWidget
{
    Q_OBJECT
public:
    Q_INVOKABLE LoadModel1(QWidget *parent = nullptr);
    ~LoadModel1();

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void custom_paintGL() override;

private:
    QOpenGLVertexArrayObject m_VAO;
    QOpenGLBuffer m_VBO;
    QOpenGLShaderProgram m_program;
};
