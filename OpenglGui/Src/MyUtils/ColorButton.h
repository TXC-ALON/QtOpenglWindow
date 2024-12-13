#ifndef COLORBUTTON_H
#define COLORBUTTON_H

#include <QApplication>
#include <QPushButton>
#include <QColorDialog>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>

class ColorButton : public QWidget
{
    Q_OBJECT

public:
    // 构造函数声明
    explicit ColorButton(QString title, QWidget *parent = nullptr);

public slots:
    void changeColor();

private:
    QPushButton *button;
    QLabel *label;
    QLabel *colorlabel;
};

#endif // COLORBUTTON_H
